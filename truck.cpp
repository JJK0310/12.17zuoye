#include "truck.h"

truck::truck()
{
    this->v = 0;
    this->carryingPackage = false;
}

void truck::step()
{
    this->v += this->a;

    if(this->v > maxV) {
        this->v = maxV;
    }
    if(this->v < 0) {
        this->v = 0;
    }
}
