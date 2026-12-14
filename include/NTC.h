

class NTC {


    public:
        NTC(int ntcPin, int uccPin);
        void init();
        float measure(float uccMillivolts);


    private:
        float toR(float millivolts, float uccMillivolts);
        float toTemperature(float resistance);
        int _ntcPin;
        int _uccPin;
        float _beta = 3176.52f;
        float _R0 = 10000.0f;
        float _T0 = 299.91f; // 25°C in Kelvin

};