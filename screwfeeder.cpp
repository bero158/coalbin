#include "binled.h"
#include "screwfeeder.h"
bool ScrewFeeder::update() {
    if ( Bounce::update()) 
        if (fell()) {
            feederStopWatch_.start();
            setFeeding(true);
            binled::mode(binled::ledMode::on);
        }
    if (rose()) {
        setLastRunDuration( feederStopWatch_.stop());
        binled::mode(binled::ledMode::off);
        setFeeding(false);
        //write something into the database
        return true;
    }
    return false;
}