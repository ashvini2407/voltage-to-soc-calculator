#include <stdio.h>

float voltage_to_soc(float voltage) {
    // Lookup table - Li-ion battery
    float v[] = {4.20, 4.15, 4.10, 4.05, 4.00, 3.95, 3.90, 3.85,
                 3.80, 3.75, 3.70, 3.65, 3.60, 3.55, 3.50, 3.45,
                 3.40, 3.30, 3.20, 3.10, 3.00};
    float soc[] = {100, 95, 90, 85, 80, 75, 70, 65,
                   60,  55, 50, 45, 40, 35, 30, 25,
                   20,  15, 10,  5,  0};
    int n = 21;

    // Range check
    if (voltage >= v[0])   return 100.0;
    if (voltage <= v[n-1]) return 0.0;

    // Linear interpolation
    for (int i = 0; i < n - 1; i++) {
        if (voltage <= v[i] && voltage >= v[i+1]) {
            float soc_val = soc[i+1] + (voltage - v[i+1]) 
                            / (v[i] - v[i+1]) 
                            * (soc[i] - soc[i+1]);
            return soc_val;
        }
    }
    return -1.0; // Error
}

int main() {
    float voltage;
    printf("Enter voltage (V): ");
    scanf("%f", &voltage);
    printf("SoC: %.2f%%\n", voltage_to_soc(voltage));
    return 0;
}