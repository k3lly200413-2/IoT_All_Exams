#ifndef GENERICCON
#define GENERICCON

class GenericConnectionState
{
private:
    int waterData;
public:
    GenericConnectionState(/* args */);
    ~GenericConnectionState();
    virtual void enterState() = 0;
    void setWaterData(int waterData);
    int getWaterData();
    virtual bool update() = 0;
};


#endif