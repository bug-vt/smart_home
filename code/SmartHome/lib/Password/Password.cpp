#include "Password.hpp"

Password::Password() : key(1697)
{
    setPassword(3752);
}

uint32_t Password::encryptedPassword()
{
    return prime * key;
}

void Password::setPassword(uint16_t newPassword)
{
    password = newPassword;
    setPrime();
}

void Password::setPrime()
{
    uint32_t newPrime;
    uint32_t temp = (uint32_t)password * 100;
    int i;
    for (i = 1; i <= 99; i += 2)
    {
        if (i % 5 == 0)
        {
            continue;
        }
        newPrime = temp;
        newPrime += i;
        if (isPrime(newPrime))
        {
            break;
        }
    }
    prime = newPrime;
}

bool Password::isPrime(uint16_t newPassword)
{
    if (newPassword % 2 == 0)
    {
        return false;
    }
    uint16_t i;
    for (i = 3; i <= sqrt(newPassword); i += 2)
    {
        if (newPassword % i == 0)
        {
            return false;
        }
    }
    return true;
}