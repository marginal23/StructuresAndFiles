/***************************************
* Автор:   Сатин Владимир              *
* Группа:  ПИ-261                      *
* Задание: Структуры и файлы           *
* Вариант: 10                          *
***************************************/

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Car {
  string brand;
  int releaseYear;
  string ownerSurname;
  string plateNumber;
};

vector<string> splitFields(const string& line) {
  size_t start = 0;
  size_t separator;
  vector<string> fields;

  separator = line.find(';');
  while (separator != string::npos) {
    fields.push_back(line.substr(start, separator - start));
    start = separator + 1;
    separator = line.find(';', start);
  }
  // The last field has no separator after it and may be empty
  fields.push_back(line.substr(start));

  return fields;
}

bool readInt(const string& text, int& value) {
  char extra;
  istringstream parser(text);

  if (!(parser >> value)) {
    return false;
  }

  // Any symbol after the number is an error, for example 2.5 or 2010abc
  return !(parser >> extra);
}

bool parseCar(const string& line, int currentYear, Car& car) {
  constexpr size_t brandIndex = 0;
  constexpr size_t yearIndex = 1;
  constexpr size_t ownerIndex = 2;
  constexpr size_t plateIndex = 3;
  constexpr size_t fieldCount = 4;
  constexpr int firstCarYear = 1886;
  vector<string> fields;

  fields = splitFields(line);
  if (fields.size() != fieldCount) {
    return false;
  }
  if (fields[brandIndex].empty() || fields[ownerIndex].empty() || fields[plateIndex].empty()) {
    return false;
  }
  if (!readInt(fields[yearIndex], car.releaseYear)) {
    return false;
  }
  if (car.releaseYear < firstCarYear || car.releaseYear > currentYear) {
    return false;
  }

  car.brand = fields[brandIndex];
  car.ownerSurname = fields[ownerIndex];
  car.plateNumber = fields[plateIndex];

  return true;
}

bool readCars(const string& inputPath, int currentYear, vector<Car>& cars) {
  constexpr size_t maxCarCount = 100;
  int lineNumber = 0;
  string line;
  Car currentCar{};
  ifstream input(inputPath);

  if (!input) {
    cout << "ERROR input" << endl;
    return false;
  }

  while (getline(input, line)) {
    ++lineNumber;
    // A file from Windows may keep the carriage return at the end of the line
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    if (cars.size() == maxCarCount || !parseCar(line, currentYear, currentCar)) {
      cout << "ERROR line " << lineNumber << endl;
      return false;
    }
    cars.push_back(currentCar);
  }

  if (input.bad()) {
    cout << "ERROR read" << endl;
    return false;
  }

  return true;
}

vector<Car> selectByBrand(const vector<Car>& cars, const string& brand) {
  vector<Car> selectedCars;

  for (size_t carIndex = 0; carIndex < cars.size(); ++carIndex) {
    if (cars[carIndex].brand == brand) {
      selectedCars.push_back(cars[carIndex]);
    }
  }

  return selectedCars;
}

// The list must not be empty
double findAverageAge(const vector<Car>& cars, int currentYear) {
  double ageSum = 0.0;

  for (size_t carIndex = 0; carIndex < cars.size(); ++carIndex) {
    ageSum += currentYear - cars[carIndex].releaseYear;
  }

  return ageSum / cars.size();
}

// The list must not be empty
Car findOldestCar(const vector<Car>& cars) {
  Car oldestCar{};

  oldestCar = cars[0];
  for (size_t carIndex = 1; carIndex < cars.size(); ++carIndex) {
    // Strict comparison keeps the first car if the years are equal
    if (cars[carIndex].releaseYear < oldestCar.releaseYear) {
      oldestCar = cars[carIndex];
    }
  }

  return oldestCar;
}

string formatCar(const Car& car) {
  ostringstream carText;

  carText << car.brand << ' ' << car.releaseYear << ' '
          << car.ownerSurname << ' ' << car.plateNumber;

  return carText.str();
}

string buildReport(const vector<Car>& cars, const string& brand, int currentYear) {
  constexpr int agePrecision = 2;
  vector<Car> selectedCars;
  ostringstream report;

  selectedCars = selectByBrand(cars, brand);

  report << fixed << setprecision(agePrecision)
         << "Cars of brand " << brand << ":\n";
  if (selectedCars.empty()) {
    report << "EMPTY (no cars of this brand)\n"
           << "Average age: NONE\n";
  } else {
    for (size_t carIndex = 0; carIndex < selectedCars.size(); ++carIndex) {
      report << formatCar(selectedCars[carIndex]) << '\n';
    }
    report << "Average age: " << findAverageAge(selectedCars, currentYear) << '\n';
  }

  if (cars.empty()) {
    report << "Oldest car in the file: NONE\n";
  } else {
    report << "Oldest car in the file: " << formatCar(findOldestCar(cars)) << '\n';
  }

  return report.str();
}

bool writeReport(const string& outputPath, const string& reportText) {
  ofstream output(outputPath);

  if (!output) {
    cout << "ERROR output" << endl;
    return false;
  }

  output << reportText;
  // Without flush a write error may stay unnoticed in the buffer
  output.flush();
  if (!output) {
    cout << "ERROR write" << endl;
    return false;
  }

  return true;
}

int main() {
  int currentYear;
  string inputPath;
  string outputPath;
  string brand;
  string yearText;
  string reportText;
  vector<Car> cars;

  cout << "Input file: ";
  getline(cin, inputPath);
  cout << "Output file: ";
  getline(cin, outputPath);
  cout << "Car brand: ";
  getline(cin, brand);
  cout << "Current year: ";
  getline(cin, yearText);
  if (!readInt(yearText, currentYear)) {
    cout << "ERROR year" << endl;
    return 1;
  }
  if (!readCars(inputPath, currentYear, cars)) {
    return 1;
  }

  reportText = buildReport(cars, brand, currentYear);

  if (!writeReport(outputPath, reportText)) {
    return 1;
  }
  cout << reportText;

  return 0;
}
