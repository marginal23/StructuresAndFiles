/***************************************
* Автор:   Сатин Владимир              *
* Группа:  ПИ-261                      *
* Задание: Структуры и файлы           *
* Вариант: 10                          *
***************************************/

#include <fstream>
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
  Car oldestCar = cars[0];

  for (size_t carIndex = 1; carIndex < cars.size(); ++carIndex) {
    // Strict comparison keeps the first car if the years are equal
    if (cars[carIndex].releaseYear < oldestCar.releaseYear) {
      oldestCar = cars[carIndex];
    }
  }

  return oldestCar;
}

int main() {
  int currentYear;
  string inputPath;
  string brand;
  string yearText;
  vector<Car> cars;
  vector<Car> selectedCars;

  cout << "Input file: ";
  getline(cin, inputPath);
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

  selectedCars = selectByBrand(cars, brand);

  cout << "Selected: " << selectedCars.size() << endl;
  if (!selectedCars.empty()) {
    cout << "Average age: " << findAverageAge(selectedCars, currentYear) << endl;
  }
  if (!cars.empty()) {
    cout << "Oldest: " << findOldestCar(cars).ownerSurname << endl;
  }

  return 0;
}
