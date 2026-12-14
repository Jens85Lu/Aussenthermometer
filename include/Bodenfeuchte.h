

class Bodenfeuchte {


    public:
        Bodenfeuchte(int pin);
        void init();
        int measure(float uccMillivolts);


    private:
        int _soilPin = 34;


};