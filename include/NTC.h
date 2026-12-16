

class NTC {


    public:
        NTC(int ntcPin);
        void init();
        float measure(float uccMillivolts, float ntcMillivolts);


    private:
        float toR(float millivolts, float uccMillivolts);
        float toTemperature(float resistance);
        int _ntcPin;
        float _beta = 3950.0f;
        float _R0 = 10000.0f;
        float _T0 = 298.15f; // 25°C in Kelvin

};
