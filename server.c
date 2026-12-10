/* Small web server for learning (Linux / macOS / WSL). */
#include <arpa/inet.h>
#include <math.h>
#include <signal.h>
#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#define PORT 8080
#define BUF 16384

static void send_all(int fd, const char *p, size_t n) {
    while (n > 0) {
        ssize_t sent = write(fd, p, n);
        if (sent <= 0) return;
        p += sent;
        n -= (size_t)sent;
    }
}

static void reply(int fd, const char *status, const char *type,
                  const char *body, size_t len) {
    char head[256];
    int n = snprintf(head, sizeof head,
        "HTTP/1.1 %s\r\nContent-Type: %s\r\nContent-Length: %zu\r\n"
        "Connection: close\r\n\r\n", status, type, len);
    send_all(fd, head, (size_t)n);
    send_all(fd, body, len);
}

static void reply_text(int fd, const char *status, const char *msg) {
    reply(fd, status, "text/plain; charset=utf-8", msg, strlen(msg));
}

static void serve_file(int fd, const char *url) {
    char path[512];
    if (strcmp(url, "/") == 0) url = "/index.html";
    const char *ext = strrchr(url, '.');
    /* Only files in this folder, and only web pages, styles, scripts and C source */
    if (strchr(url + 1, '/') || strstr(url, "..") || !ext ||
        (strcmp(ext, ".html") && strcmp(ext, ".css") && strcmp(ext, ".js") && strcmp(ext, ".c"))) {
        reply_text(fd, "404 Not Found", "Page not found");
        return;
    }
    snprintf(path, sizeof path, ".%s", url);

    FILE *f = fopen(path, "rb");
    if (!f) { reply_text(fd, "404 Not Found", "Page not found"); return; }

    static char data[65536];   /* max file size: 64 KB */
    size_t len = fread(data, 1, sizeof data, f);
    fclose(f);

    const char *type = "text/plain; charset=utf-8";
    if (ext && !strcmp(ext, ".html")) type = "text/html; charset=utf-8";
    else if (ext && !strcmp(ext, ".css")) type = "text/css";
    else if (ext && !strcmp(ext, ".js")) type = "text/javascript";
    reply(fd, "200 OK", type, data, len);
}

/* Read the headers, then the whole body given by Content-Length. */
static char *read_request(int fd, char *buf) {
    size_t used = 0, need = 0;
    char *body = NULL;
    while (used < BUF - 1) {
        ssize_t n = read(fd, buf + used, BUF - 1 - used);
        if (n <= 0) return NULL;
        used += (size_t)n;
        buf[used] = '\0';
        if (!body && (body = strstr(buf, "\r\n\r\n"))) {
            body += 4;
            char *cl = strstr(buf, "Content-Length:");
            if (!cl) cl = strstr(buf, "content-length:");
            if (cl && cl < body) need = strtoul(cl + 15, NULL, 10);
        }
        if (body && used - (size_t)(body - buf) >= need) return body;
    }
    return NULL;
}

float calculateTurnsRatio(float, float);   /* from transformer_calc.c */
float calculateEfficiency(float, float);
float calculateLoading(float, float);

/* Read one number from form data such as "v1=230&v2=115". */
static int get_value(const char *body, const char *key, float *out) {
    size_t k = strlen(key);
    const char *p = body;
    while (p && !(strncmp(p, key, k) == 0 && p[k] == '=')) {
        p = strchr(p, '&');
        if (p) p++;
    }
    if (!p) return 0;
    p += k + 1;

    char text[64];
    size_t n = 0;
    while (*p && *p != '&' && n < sizeof text - 1) {
        if (!strncmp(p, "%2B", 3)) { text[n++] = '+'; p += 3; }
        else text[n++] = *p++;
    }
    text[n] = '\0';
    char *end;
    *out = strtof(text, &end);
    return end != text && *end == '\0' && isfinite(*out);
}

static void handle_transformer(int fd, const char *body) {
    float v1, v2, in, out, s, rated;
    if (!get_value(body, "v1", &v1) || !get_value(body, "v2", &v2) ||
        !get_value(body, "input", &in) || !get_value(body, "output", &out) ||
        !get_value(body, "apparent", &s) || !get_value(body, "rated", &rated)) {
        reply_text(fd, "400 Bad Request", "Enter a number in every field.");
        return;
    }
    if (v1 <= 0 || v2 <= 0 || in <= 0 || out < 0 || out > in || s < 0 || rated <= 0) {
        reply_text(fd, "400 Bad Request",
            "Check values: voltages, input and rated power must be above 0, "
            "and output must be between 0 and input.");
        return;
    }
    char json[512];
    int n = snprintf(json, sizeof json,
        "{\"ratio\":%.4g,\"efficiency\":%.2f,\"loading\":%.2f,\"losses\":%.6g}",
        calculateTurnsRatio(v1, v2), calculateEfficiency(out, in),
        calculateLoading(s, rated), in - out);
    reply(fd, "200 OK", "application/json", json, (size_t)n);
}

/* Body: "<module> <numbers...>". Runs that C program with the numbers as input. */
static void handle_run(int fd, const char *body) {
    char name[8];
    int skip = 0;
    if (sscanf(body, "%7s %n", name, &skip) != 1 ||
        (strcmp(name, "dc") && strcmp(name, "ac") && strcmp(name, "energy") && strcmp(name, "campus")) ||
        strspn(body + skip, "0123456789.+-eE \n") != strlen(body + skip)) {
        reply_text(fd, "400 Bad Request", "Enter numbers only.");
        return;
    }
    char in[48];   /* each request gets its own input file */
    snprintf(in, sizeof in, "run_input_%ld.txt", (long)getpid());
    FILE *f = fopen(in, "w");
    if (!f) { reply_text(fd, "500 Internal Server Error", "Server error"); return; }
    fputs(body + skip, f);
    fclose(f);

    char cmd[128], out[8192];
    snprintf(cmd, sizeof cmd, "./run_%s < %s", name, in);
    FILE *p = popen(cmd, "r");
    if (!p) { unlink(in); reply_text(fd, "500 Internal Server Error", "Server error"); return; }
    size_t n = fread(out, 1, sizeof out - 1, p);
    out[n] = '\0';
    int bad = pclose(p) != 0;
    unlink(in);
    if (bad) reply_text(fd, "500 Internal Server Error", "Run build.sh first.");
    else reply_text(fd, "200 OK", out);
}

static void handle(int fd) {
    char buf[BUF], method[8], url[256];
    char *body = read_request(fd, buf);
    if (!body || sscanf(buf, "%7s %255s", method, url) != 2) return;
    url[strcspn(url, "?")] = '\0';

    if (!strcmp(method, "GET") && !strcmp(url, "/api/hello")) {
        reply_text(fd, "200 OK", "Hello from the C backend!");
    } else if (!strcmp(method, "POST") && !strcmp(url, "/api/contact")) {
        FILE *f = fopen("messages.txt", "a");
        if (!f) { reply_text(fd, "500 Internal Server Error", "Could not save"); return; }
        fprintf(f, "%s\n", body);   /* stored URL-encoded */
        fclose(f);
        reply_text(fd, "200 OK", "Message sent.");
    } else if (!strcmp(method, "POST") && !strcmp(url, "/api/transformer")) {
        handle_transformer(fd, body);
    } else if (!strcmp(method, "POST") && !strcmp(url, "/api/run")) {
        handle_run(fd, body);
    } else if (!strcmp(method, "GET")) {
        serve_file(fd, url);
    } else {
        reply_text(fd, "405 Method Not Allowed", "Not allowed");
    }
}

int main(void) {
    signal(SIGPIPE, SIG_IGN);
    int server = socket(AF_INET, SOCK_STREAM, 0);
    int yes = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);

    /* On a host such as Render, PORT is set and visitors come from outside, so listen on
       all addresses on that port. On your own computer, stay on localhost:8080. */
    const char *env = getenv("PORT");
    int port = env ? atoi(env) : PORT;
    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(env ? INADDR_ANY : INADDR_LOOPBACK);
    addr.sin_port = htons((unsigned short)port);

    if (server < 0 || bind(server, (struct sockaddr *)&addr, sizeof addr) < 0 ||
        listen(server, 16) < 0) {
        perror("server");
        return 1;
    }
    printf("Open http://localhost:%d\n", port);
    fflush(stdout);

    int active = 0;
    for (;;) {
        int client = accept(server, NULL, NULL);
        if (client < 0) continue;
        while (waitpid(-1, NULL, WNOHANG) > 0) active--;   /* collect finished requests */
        if (active >= 64) {
            reply_text(client, "503 Service Unavailable", "Server busy. Try again.");
            close(client);
            continue;
        }
        pid_t pid = fork();
        if (pid == 0) {                 /* child: serves this one request */
            close(server);
            struct timeval tv = {2, 0};   /* drop idle connections */
            setsockopt(client, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof tv);
            alarm(15);                  /* never run longer than 15 seconds */
            handle(client);
            close(client);
            _exit(0);
        }
        if (pid > 0) active++;
        close(client);
    }
}
