#include <stdio.h>

void calculateFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets) {
    if (fuel <= 0) {
        printf("Fuel exhausted at Planet %d! Mission failed.\n", planet);
        return; // base case: out of fuel
    }
    if (planet > totalPlanets) {
        printf("Mission completed! Fuel remaining = %d\n", fuel);
        return; // base case: all planets visited
    }

    // Consume fuel
    fuel -= consumption;

    // Apply recharge zones (example: every 2nd planet)
    if (planet % 2 == 0) fuel += recharge;

    // Solar bonus every 4th planet
    if (planet % 4 == 0) fuel += solarBonus;

    printf("Planet %d: Fuel Remaining = %d\n", planet, fuel);

    calculateFuel(fuel, consumption, recharge, solarBonus, planet + 1, totalPlanets);
}

int main() {
    int initialFuel = 100;
    int consumption = 10;
    int recharge = 5;
    int solarBonus = 20;
    int totalPlanets = 6;

    calculateFuel(initialFuel, consumption, recharge, solarBonus, 1, totalPlanets);
    return 0;
}

