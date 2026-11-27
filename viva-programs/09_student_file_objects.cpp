#include <fstream>
#include <iostream>
#include <limits>

class Student {
public:
    char name[50]{};
    int age = 0;
    char sex = '\0';
    float height = 0.0F;
    float weight = 0.0F;
};

int main() {
    int count = 0;
    std::cout << "Number of students: ";
    if (!(std::cin >> count) || count < 0) {
        std::cerr << "Enter a non-negative student count.\n";
        return 1;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::ofstream output("students.dat", std::ios::binary);
    if (!output) {
        std::cerr << "Could not open students.dat for writing.\n";
        return 1;
    }

    for (int index = 0; index < count; ++index) {
        Student student;
        std::cout << "Student " << index + 1 << " name: ";
        std::cin.getline(student.name, sizeof(student.name));
        if (!std::cin) {
            std::cerr << "Name must fit in 49 characters.\n";
            return 1;
        }

        std::cout << "Age, sex (M/F), height, weight: ";
        if (!(std::cin >> student.age >> student.sex >> student.height >>
              student.weight)) {
            std::cerr << "Invalid student details.\n";
            return 1;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        output.write(reinterpret_cast<const char*>(&student), sizeof(student));
        if (!output) {
            std::cerr << "Failed to write a student record.\n";
            return 1;
        }
    }
    output.close();
    if (!output) {
        std::cerr << "Failed to close students.dat after writing.\n";
        return 1;
    }

    std::ifstream input("students.dat", std::ios::binary);
    if (!input) {
        std::cerr << "Could not open students.dat for reading.\n";
        return 1;
    }

    std::cout << "Student records:\n";
    Student student;
    while (input.read(reinterpret_cast<char*>(&student), sizeof(student))) {
        std::cout << "Name: " << student.name << ", Age: " << student.age
                  << ", Sex: " << student.sex << ", Height: " << student.height
                  << ", Weight: " << student.weight << '\n';
    }
    if (!input.eof() || input.gcount() != 0) {
        std::cerr << "An error occurred while reading students.dat.\n";
        return 1;
    }
}
