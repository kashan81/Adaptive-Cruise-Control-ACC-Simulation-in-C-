#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

// ================= VEHICLE =================
class Vehicle {
public:
    float speed;      // km/h
    float position;   // meters

    Vehicle(float s = 0, float p = 0) {
        speed = s;
        position = p;
    }

    void accelerate(float value) {
        speed += value;
        if (speed > 120) speed = 120;
    }

    void brake(float value) {
        speed -= value;
        if (speed < 0) speed = 0;
    }

    void updatePosition() {
        float speed_ms = speed / 3.6;
        position += speed_ms;
    }
};

// ================= ACC SYSTEM =================
class ACCSystem {
private:
    float reactionTime;
    float targetSpeed;

public:
    ACCSystem(float rt, float ts) {
        reactionTime = rt;
        targetSpeed = ts;
    }

    float calculateSafeDistance(float speed) {
        float speed_ms = speed / 3.6;
        return (speed_ms * reactionTime) + (speed_ms * speed_ms) / 10;
    }

    string control(Vehicle &ego, vector<Vehicle> &traffic) {

        Vehicle* closest = nullptr;
        float minDistance = 1e9;

        for (auto &v : traffic) {
            float dist = v.position - ego.position;
            if (dist > 0 && dist < minDistance) {
                minDistance = dist;
                closest = &v;
            }
        }

        // No vehicle ahead → cruise
        if (!closest) {
            if (ego.speed < targetSpeed) {
                ego.accelerate(1.5);
                return "CRUISE ACCEL";
            } else {
                return "CRUISE HOLD";
            }
        }

        float distance = minDistance;
        float safeDistance = calculateSafeDistance(ego.speed);

        // CRITICAL
        if (distance < safeDistance * 0.5) {
            ego.brake(6);
            return "CRITICAL BRAKE";
        }

        // WARNING
        if (distance < safeDistance) {
            ego.brake(3);
            return "CONTROLLED BRAKE";
        }

        // MATCH SPEED ZONE
        if (distance <= safeDistance + 15) {

            if (ego.speed > closest->speed) {
                ego.brake(1);
                return "MATCH (DECEL)";
            }
            else if (ego.speed < closest->speed && ego.speed < targetSpeed) {
                ego.accelerate(1);
                return "MATCH (ACCEL)";
            }
            else {
                return "STABLE FOLLOW";
            }
        }

        // FREE ROAD → go to target speed
        if (ego.speed < targetSpeed) {
            ego.accelerate(2);
            return "FREE ACCEL";
        }

        return "TARGET HOLD";
    }
};

// ================= SIMULATION =================
class Simulation {
private:
    Vehicle ego;
    vector<Vehicle> traffic;
    ACCSystem acc;

public:
    Simulation(float targetSpeed)
        : acc(1.5, targetSpeed) {

        ego = Vehicle(0, 0);

        // traffic vehicles
        traffic.push_back(Vehicle(40, 100));
        traffic.push_back(Vehicle(50, 220));
        traffic.push_back(Vehicle(35, 350));
    }

    void run() {

        cout << "\n===== ADVANCED ACC SIMULATION =====\n";

        for (int t = 0; t < 40; t++) {

            ego.updatePosition();

            for (auto &v : traffic) {
                v.updatePosition();
            }

            string action = acc.control(ego, traffic);

            // find nearest vehicle
            float minDist = 1e9;
            float frontSpeed = 0;

            for (auto &v : traffic) {
                float d = v.position - ego.position;
                if (d > 0 && d < minDist) {
                    minDist = d;
                    frontSpeed = v.speed;
                }
            }

            float safeDist = acc.calculateSafeDistance(ego.speed);

            // CLEAN OUTPUT
            cout << fixed << setprecision(2);

            cout << "\n----------------------------------";
            cout << "\nTime: " << t << " sec";
            cout << "\nEgo Speed: " << ego.speed << " km/h";
            cout << "\nFront Speed: " << frontSpeed << " km/h";
            cout << "\nDistance: " << minDist << " m";
            cout << "\nSafe Distance: " << safeDist << " m";
            cout << "\nState: " << action << endl;

            if (minDist <= 0) {
                cout << "\n💥 COLLISION DETECTED\n";
                break;
            }
        }

        cout << "\n===== SIMULATION COMPLETE =====\n";
    }
};

// ================= MAIN =================
int main() {

    float targetSpeed;

    cout << "Enter target cruise speed (km/h): ";
    cin >> targetSpeed;

    Simulation sim(targetSpeed);
    sim.run();

    return 0;
}