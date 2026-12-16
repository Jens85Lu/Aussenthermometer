

class EMA
{
public:
    EMA(float tau, float sampleInterval);

    float update(float measurement);
    void reset(float value);

private:
    float alpha;
    float value;
    bool initialized = false;
};