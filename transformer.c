#include<stdio.h>
float calculateTurnsRatio(float , float );

float calculateTurnsRatio(float V1,float V2)
{
    if(V2==0){
printf("error:v2 cannot be zero");
    }
    return V1/V2;
}
float calculateEfficiency(float , float);

float calculateEfficiency(float output, float input)
{
  return output/input*100;  
} 
float calculateLoading(float,float);

float calculateLoading(float apparentPower,float ratedPower){
    
   if(ratedPower==0){
    printf("error:ratedPower cannot be zero\n");
   }
   return apparentPower/ratedPower*100;
}
int main(void){


    /*calculation of turns ratio*/
 float V1,V2;

 printf("enter the primary voltage :\n");
 scanf("%f",&V1);
 
 printf("enter the secondary voltage :\n");
 scanf("%f",&V2);

 printf("The turns ratio of the transformer is %f\n",calculateTurnsRatio(V1,V2));

 
 /*calculation of efficiency*/
 float input,output;

 printf("enter the input power :\n");
 scanf("%f",&input);

 printf("enter the output power :\n");
 scanf("%f",&output);

 if(input>0 && output>=0)
{
    printf("The efficiency of the transformer is %f%%\n",calculateEfficiency(output,input));
}
else{
    printf("error:invalid input or output\n");
}


/*calculation of loading*/
float apparentPower,ratedPower;

printf("enter the apparent power :\n");
scanf("%f",&apparentPower);

printf("enter the rated power :\n");
scanf("%f",&ratedPower);

printf("percentage loading is %f%%\n",calculateLoading(apparentPower,ratedPower));

/*calculations of losses*/
printf("total losses = copper loss+ iron loss = %fW",input-output);

    return 0;
}