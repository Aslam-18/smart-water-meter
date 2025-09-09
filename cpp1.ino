const int sensorPin = 2;
int X;
int Y;
float TIME = 0;
float WATER = 0;
float TOTAL = 0;
float LS = 0;
const float COST_PER_LITER = 20.0;

unsigned long lastUpdateTime = 0;

void setup() {
    Serial.begin(115200);
    Serial.println("Water Flow Meter Initialized");
    pinMode(sensorPin, INPUT);
}

void loop() {
    unsigned long currentTime = millis();

    if (currentTime - lastUpdateTime >= 2000) {
        X = pulseIn(sensorPin, HIGH, 5000);
        Y = pulseIn(sensorPin, LOW, 5000);
        TIME = X + Y;

        if (TIME > 0) {
            WATER = (4000000.0 / TIME) / 7.5;
            LS = WATER / 60;

            TOTAL += LS * 2;

            float cost = TOTAL * COST_PER_LITER;

            Serial.println("Current Water Flow Data:");
            Serial.print("  Flow Rate: ");
            Serial.print(WATER, 2);
            Serial.println(" L/min");

            Serial.print("  Total Volume: ");
            Serial.print(TOTAL, 2);
            Serial.println(" L");

            Serial.print("  Total Cost: Rs. ");
            Serial.println(cost, 2);

            Serial.println("---------------------------");
        } else {
            Serial.println("No pulse detected");
        }

        lastUpdateTime = currentTime;
    }
}
