#ifndef TRUCK_H
#define TRUCK_H

class truck
{
public:
    truck();
    void step();

    double getV() {
        return v;
    }

    double getA() {
        return a;
    }

    void setA(double a) {
        this->a = a;
    }

    void setMaxSpeed(double maxV) {
        this->maxV = maxV;
    }

    bool hasPackage() const {
        return carryingPackage;
    }

    void setPackageStatus(bool status) {
        carryingPackage = status;
    }

private:
    double a;
    double v;
    double maxV;
    bool carryingPackage;
};
#endif // TRUCK_H
