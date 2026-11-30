#include "catch.hpp"

#include "Temp.hpp"
#include "Humidity.hpp"
#include "Light.hpp"

using namespace Catch::literals; // for Approx
#define EPSILON 0.01 


/***************************************************************************
 * Unit test for Temperature
 * *************************************************************************/
TEST_CASE("Test temperature default constructor", "[Temperature]")
{
    Temperature tempSensor;
    REQUIRE(tempSensor.getSampleRate() == 1000);
    REQUIRE(tempSensor.currentTemp() == 0.0);
}
TEST_CASE("Test temperature parameterize constructor", "[Temperature]")
{
    Temperature tempSensor(1);
    REQUIRE(tempSensor.getSampleRate() == 1);
    REQUIRE(tempSensor.currentTemp() == 0.0);
}

TEST_CASE("Test currentTemp method", "[Temperature]")
{
    Temperature tempSensor;
    //initial condition
    REQUIRE(tempSensor.currentTemp() == 0.0);
    //Read temperature
    REQUIRE(tempSensor.updateTemp(2.53));
    REQUIRE(tempSensor.currentTemp() == Approx(75.86).margin(EPSILON));
    REQUIRE(tempSensor.updateTemp(2.2));
    REQUIRE(tempSensor.currentTemp() == Approx(88.66).margin(EPSILON));
}

TEST_CASE("Test updateTemp method", "[Temperature]")
{
    Temperature tempSensor;
    //initial condition
    REQUIRE(tempSensor.currentTemp() == 0.0);
    //invalid voltage
    REQUIRE(tempSensor.updateTemp(5.0) == false);
    REQUIRE(tempSensor.currentTemp() == 0.0); //no change
    REQUIRE(tempSensor.updateTemp(0.0) == false);
    REQUIRE(tempSensor.currentTemp() == 0.0); //no change
    //valid voltage
    REQUIRE(tempSensor.updateTemp(3.2));
    REQUIRE(tempSensor.currentTemp() != 0.0); //update
}

TEST_CASE("Test isHighTemp method", "[Temperature]")
{
    Temperature tempSensor;
    //initial condition
    REQUIRE(tempSensor.isHighTemp() == false);
    //tempurature exceed threshold
    tempSensor.updateTemp(2.2);
    CHECK(tempSensor.currentTemp() > HOT);
    REQUIRE(tempSensor.isHighTemp());
    //tempurature below threshold
    tempSensor.updateTemp(3.2);
    CHECK(tempSensor.currentTemp() <= HOT);
    REQUIRE(tempSensor.isHighTemp() == false);
}

TEST_CASE("Test temperature getSampleRate method", "[Temperature]")
{
    Temperature tempSensor;
    REQUIRE(tempSensor.getSampleRate() == 1000);
}

/****************************************************************************
 * Unit test for Humidity
 * **************************************************************************/

TEST_CASE("Test humidity default constructor", "[Humidity]")
{
    Humidity humSensor;
    REQUIRE(humSensor.currentHumidity() == 0.0);
    REQUIRE(humSensor.getSampleRate() == 1000);
}

TEST_CASE("Test humidity parameterize constructor", "[Humidity]")
{
    Humidity humSensor(100);
    REQUIRE(humSensor.getSampleRate() == 100);
    REQUIRE(humSensor.currentHumidity() == 0.0);
}

TEST_CASE("Test updateHumidity method", "[Humidity]")
{
    Humidity humSensor;
    //initial condition
    REQUIRE(humSensor.currentHumidity() == 0.0);
    //invalid voltage
    REQUIRE(humSensor.updateHumidity(2.4) == false);
    REQUIRE(humSensor.currentHumidity() == 0.0); //no change
    REQUIRE(humSensor.updateHumidity(3.6) == false);
    REQUIRE(humSensor.currentHumidity() == 0.0); //no change
    //valid voltage
    REQUIRE(humSensor.updateHumidity(2.9));
    REQUIRE(humSensor.currentHumidity() != 0.0); //update
}

TEST_CASE("Test currentHumidity method", "[Humidity]")
{
    Humidity humSensor;
    //initial condition
    REQUIRE(humSensor.currentHumidity() == 0.0);
    //Read humidity
    humSensor.updateHumidity(2.6);
    REQUIRE(humSensor.currentHumidity() == Approx(81.14).margin(EPSILON));
    humSensor.updateHumidity(3.4);
    REQUIRE(humSensor.currentHumidity() == Approx(37.05).margin(EPSILON));
}

TEST_CASE("Test humidity getSampleRate method", "[Humidity]")
{
    Humidity humSensor;
    REQUIRE(humSensor.getSampleRate() == 1000);
}

/****************************************************************************
 * Unit test for Light
 * **************************************************************************/

TEST_CASE("Test Light default constructor", "[Light]")
{
    Light lightSensor;
    REQUIRE(lightSensor.isDark() == true);
}
