#include <array>
#include <fstream>
#include <iostream>
#include <limits>
#include <type_traits>

using namespace std;

class Student {
private:
    array<char, 50> name_{};
    int age_ = 0;
    char sex_ = '\0';
    float height_ = 0.0F;
    float weight_ = 0.0F;

public:
    bool readName(istream& input) {
        return static_cast<bool>(
            input.getline(name_.data(), static_cast<streamsize>(name_.size())));
    }

    bool readDetails(istream& input) {
        if (!(input >> age_ >> sex_ >> height_ >> weight_)) {
            return false;
        }
        input.ignore(numeric_limits<streamsize>::max(), '\n');
        return true;
    }

    void display(ostream& output) const {
        output << "Name: " << name_.data() << ", Age: " << age_
               << ", Sex: " << sex_ << ", Height: " << height_
               << ", Weight: " << weight_ << '\n';
    }
};

static_assert(is_trivially_copyable_v<Student>,
              "Binary object I/O requires a trivially copyable Student");

int main() {
    int count = 0;
    cout << "Number of students: ";
    if (!(cin >> count) || count < 0) {
        cerr << "Enter a non-negative student count.\n";
        return 1;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    ofstream output("students.dat", ios::binary);
    if (!output) {
        cerr << "Could not open students.dat for writing.\n";
        return 1;
    }

    for (int index = 0; index < count; ++index) {
        Student student;
        cout << "Student " << index + 1 << " name: ";
        if (!student.readName(cin)) {
            cerr << "Name must fit in 49 characters.\n";
            return 1;
        }

        cout << "Age, sex (M/F), height, weight: ";
        if (!student.readDetails(cin)) {
            cerr << "Invalid student details.\n";
            return 1;
        }

        output.write(reinterpret_cast<const char*>(&student),
                     static_cast<streamsize>(sizeof(student)));
        if (!output) {
            cerr << "Failed to write a student record.\n";
            return 1;
        }
    }
    output.close();
    if (!output) {
        cerr << "Failed to close students.dat after writing.\n";
        return 1;
    }

    ifstream input("students.dat", ios::binary);
    if (!input) {
        cerr << "Could not open students.dat for reading.\n";
        return 1;
    }

    cout << "Student records:\n";
    Student student;
    while (input.read(reinterpret_cast<char*>(&student),
                      static_cast<streamsize>(sizeof(student)))) {
        student.display(cout);
    }
    if (!input.eof() || input.gcount() != 0) {
        cerr << "An error occurred while reading students.dat.\n";
        return 1;
    }
}
