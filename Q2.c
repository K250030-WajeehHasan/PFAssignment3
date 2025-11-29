#include <stdio.h>
void calculateFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets)
{
    if ((fuel <= 0) || (planet > totalPlanets))
    {
        if (fuel <= 0)
            printf("Ran out of fuel at planet %d\n", planet);
        else
            printf("Made it past all %d planets Fuel left=%d\n", totalPlanets, fuel);
        return;
    }
    fuel = fuel - consumption + recharge;
    if ((planet % 4) == 0)
        fuel = fuel + solarBonus;
    printf("Planet %d reporting...Fuel now -> %d\n", planet, fuel);
    calculateFuel(fuel, consumption, recharge, solarBonus, planet + 1, totalPlanets);
}
int main()
{
    int fuel, consumption, recharge, solarBonus, totalPlanets;
    printf("Enter initial fuel: ");
    scanf("%d", &fuel);
    printf("Enter fuel consumption per planet: ");
    scanf("%d", &consumption);
    printf("Enter recharge per gravitational zone: ");
    scanf("%d", &recharge);
    printf("Enter solar recharge bonus: ");
    scanf("%d", &solarBonus);
    printf("Enter total number of planets: ");
    scanf("%d", &totalPlanets);
    calculateFuel(fuel, consumption, recharge, solarBonus, 1, totalPlanets);
    return 0;
}