/* Formulas from transformer.c. Input checks are done before calling these. */
float calculateTurnsRatio(float V1, float V2) { return V1 / V2; }
float calculateEfficiency(float output, float input) { return output / input * 100; }
float calculateLoading(float apparentPower, float ratedPower) { return apparentPower / ratedPower * 100; }
