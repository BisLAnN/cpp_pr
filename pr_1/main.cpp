#include <iostream>
#include <cmath>
#include <cstdlib>
using namespace std;

//1
void task1() {
    double a, b;
    cout << "Right Triangle" << endl;
    cout << "Enter two catheti: ";
    cin >> a >> b;

    double hypotenuse = sqrt(a * a + b * b);
    double perimeter = a + b + hypotenuse;
    double area = (a * b) / 2;

    cout << "Hypotenuse: " << hypotenuse << endl;
    cout << "Perimeter: " << perimeter << endl;
    cout << "Area: " << area << endl;
}
//2
void task2() {
    double A, B, angleC_deg;
    cout << "Triangle with sides A, B and angle C between them" << endl;
    cout << "Enter sides A, B and included angle C (degrees): ";
    cin >> A >> B >> angleC_deg;

    double angleC_rad = angleC_deg * M_PI / 180.0;
    double C = sqrt(A * A + B * B - 2 * A * B * cos(angleC_rad));

    double angleA_rad = asin((A * sin(angleC_rad)) / C);
    double angleB_rad = M_PI - angleA_rad - angleC_rad;

    double angleA_deg = angleA_rad * 180.0 / M_PI;
    double angleB_deg = angleB_rad * 180.0 / M_PI;

    cout << "Side C = " << C << endl;
    cout << "Angle A = " << angleA_deg << "°" << endl;
    cout << "Angle B = " << angleB_deg << "°" << endl;
}
//3
void task3() {
    double r, h;
    cout << "Volume of Cylinder" << endl;
    cout << "Enter radius and height: ";
    cin >> r >> h;

    double volume = M_PI * r * r * h;
    cout << "Volume = " << volume << endl;
}

void task4() {
    double x1, y1, x2, y2, x3, y3;
    cout << "Triangle by Coordinates" << endl;
    cout << "Enter coordinates of A (x1 y1): ";
    cin >> x1 >> y1;
    cout << "Enter coordinates of B (x2 y2): ";
    cin >> x2 >> y2;
    cout << "Enter coordinates of C (x3 y3): ";
    cin >> x3 >> y3;

    double AB = sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
    double BC = sqrt(pow(x3 - x2, 2) + pow(y3 - y2, 2));
    double CA = sqrt(pow(x1 - x3, 2) + pow(y1 - y3, 2));

    double perimeter = AB + BC + CA;
    double area = fabs(x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2)) / 2;

    cout << "Perimeter = " << perimeter << endl;
    cout << "Area = " << area << endl;
}
//5
void task5() {
    double a, b;
    cout << "Rectangle" << endl;
    cout << "Enter sides a and b: ";
    cin >> a >> b;

    double perimeter = 2 * (a + b);
    double area = a * b;
    double diagonal = sqrt(a * a + b * b);

    cout << "Perimeter = " << perimeter << endl;
    cout << "Area = " << area << endl;
    cout << "Diagonal = " << diagonal << endl;
}

void option9() {
    int K;
    cout << "Enter a number greater than 99: ";
    cin >> K;

    if (K <= 99) {
        cout << "Error: number must be greater than 99!" << endl;
        return;
    }

    int part1 = K / 1000;
    int part2 = K % 100;
    int result = part1 * 100 + part2;

    cout << "After removing hundreds digit: " << result << endl;

    double a, b, c;
    cout << "\nEnter three numbers to find their average: ";
    cin >> a >> b >> c;
    double mean = (a + b + c) / 3.0;
    cout << "Arithmetic mean = " << mean << endl;
}

int main() {
    int choice;

    do {
        cout << "\n===============================" << endl;
        cout << "   MATH & GEOMETRY SOLUTIONS" << endl;
        cout << "===============================" << endl;
        cout << "1. Right triangle (hypotenuse, perimeter, area)" << endl;
        cout << "2. Triangle (A, B, and angle C)" << endl;
        cout << "3. Cylinder volume" << endl;
        cout << "4. Triangle by coordinates" << endl;
        cout << "5. Rectangle (perimeter, area, diagonal)" << endl;
        cout << "9. Option 9 tasks" << endl;
        cout << "0. Exit" << endl;
        cout << "Choose a task: ";
        cin >> choice;

        switch (choice) {
        case 1: task1(); break;
        case 2: task2(); break;
        case 3: task3(); break;
        case 4: task4(); break;
        case 5: task5(); break;
        case 9: option9(); break;
        case 0: cout << "Exiting program..." << endl; break;
        default: cout << "Invalid option! Try again." << endl;
        }

    } while (choice != 0);

    return 0;
}