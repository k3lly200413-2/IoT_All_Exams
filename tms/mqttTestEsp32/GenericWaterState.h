#ifndef GENERIC
#define GENERIC

class GenericWaterState
{
private:
    /* data */
public:
    GenericWaterState(/* args */);
    ~GenericWaterState();
    virtual int update() = 0;
};



#endif