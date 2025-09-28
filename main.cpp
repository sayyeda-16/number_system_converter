// Group 8: Sayyeda Faruqui, Kaira Subramaniam, Kyle Siwazalian, Mohammad Taqi 
// SOFE 2850U: Natural Foundations of Information Technology
// Assignment 1: Part A
// Write a C++ program to build a calculator that can convert numbers between
// the aforementioned numbering systems (hexadecimal, binary, and decimal),
// including numbers with fractional parts. September 30, 2024

// Import all necessary C++ libraries for this program
#include <cctype>
#include <cmath>
#include <iostream>
#include <string>

using namespace std;

// Function to validate the input number and base
bool ValidateInput(const string &input, int base) {
  int pointCount = 0;    // Initialize the point count to 0
  for (char c : input) { // Loop through each character in the input string
    if (c == '.') {
      pointCount++; // Increment the point count if a decimal point is found
      if (pointCount > 1)
        return false; // Only one decimal point allowed
    } else if (base == 10 && !isdigit(c)) {
      return false; // Decimal should have only digits 0-9
    } else if (base == 2 && (c != '0' && c != '1')) {
      return false; // Binary should have only 0 or 1
    } else if (base == 16 && !isxdigit(c)) {
      return false; // Hexadecimal should have 0-9 or A-F
    }
  }
  return true;
}

// Function to convert integer part of the number to decimal
long long convertIntPartToDecimal(const string &intPart, int base) {
  long long result = 0;          // Initialize the result to 0
  int length = intPart.length(); // Get the length of the integer part
  for (int i = 0; i < length;
       ++i) {            // Loop through each digit in the integer part
    char c = intPart[i]; // Get the current digit
    int digit = isdigit(c)
                    ? c - '0'
                    : toupper(c) - 'A' + 10; // Convert the digit to an integer
    result += digit * pow(base, length - i - 1); // Add the digit to the result
  }
  return result;
}

// Function to convert fractional part of the number to decimal
double convertFractionPartToDecimal(const string &fracPart, int base) {
  double result = 0.0;            // Initialize the result to 0
  int length = fracPart.length(); // Get the length of the fractional part
  for (int i = 0; i < length;
       ++i) {             // Loop through each digit in the fractional part
    char c = fracPart[i]; // Get the current digit
    int digit = isdigit(c)
                    ? c - '0'
                    : toupper(c) - 'A' + 10; // Convert the digit to an integer
    result += digit * pow(base, -(i + 1));   // Add the digit to the result
  }
  return result; // Return the result
}

// Function to split the input number into integer and fractional parts
void splitNumber(const string &input, string &intPart, string &fracPart) {
  size_t pointPos = input.find('.'); // Find the position of the decimal point
  if (pointPos != string::npos) {    // Check if a decimal point is found
    intPart = input.substr(
        0, pointPos); // Get the integer part using the substring function
    fracPart = input.substr(
        pointPos + 1); // Get the fractional part using the substring function
  } else {
    intPart = input; // If no decimal point is found, set the integer part to
                     // the entire input
    fracPart = "";   // Set the fractional part to an empty string
  }
}

// Function to convert from any base to decimal
double convertToDecimal(const string &input, int base) {
  string intPart, fracPart; // Initialize integer and fractional parts
  splitNumber(input, intPart,
              fracPart); // Split the input number into integer and fractional
                         // parts by calling the spliNumber function

  long long integerPart = convertIntPartToDecimal(
      intPart, base); // Convert the integer part to decimal by calling the
                      // convertIntPartToDecimal function
  double fractionalPart =
      fracPart.empty()
          ? 0.0
          : convertFractionPartToDecimal(
                fracPart,
                base); // Convert the fractional part to decimal by calling the
                       // convertFractionPartToDecimal function

  return integerPart +
         fractionalPart; // Return the sum of the integer and fractional parts
}

// Function to convert decimal integer part to the target base
string convertFromDecimalInt(long long number, int targetBase) {
  string result = "";                 // Initialize the result string
  string digits = "0123456789ABCDEF"; // Define the digits for the target base
                                      // (16 digits for hexadecimal)

  if (number == 0)
    return "0"; // If the number is 0, return "0"

  while (number > 0) { // Loop until the number becomes 0
    result = digits[number % targetBase] +
             result; // Add the remainder of the number divided by the target
                     // base to the result string
    number /= targetBase; // Divide the number by the target base
  }
  return result; // Return the result string
}

// Function to convert decimal fractional part to the target base
string convertFromDecimalFraction(double fraction, int targetBase,
                                  int precision = 6) { // Default precision is 6
  string result = ""; // Initialize the result string to an empty string
  string digits = "0123456789ABCDEF"; // Define the digits for the target base
                                      // (16 digits for hexadecimal)

  while (
      fraction > 0 &&
      precision--) { // Loop until the fraction becomes 0 or precision becomes 0
    fraction *= targetBase; // Multiply the fraction by the target base
    int digit =
        static_cast<int>(fraction); // Convert the fraction to an integer
    result += digits[digit];        // Add the digit to the result string
    fraction -= digit;              // Subtract the digit from the fraction
  }
  return result; // Return the result string
}

// Main conversion function
string convert_number(string input, int sourceBase,
                      int targetBase) {    // Pass down the input, source, and
                                           // target base as parameters
  if (!ValidateInput(input, sourceBase)) { // Check if the input is valid by
                                           // calling the ValidateInput function
    return "Invalid input!"; // If not valid, return "Invalid input!"
  }

  double decimalValue = convertToDecimal(
      input, sourceBase); // Convert the input number to decimal by calling the
                          // convertToDecimal function
  long long integerPart = static_cast<long long>(
      decimalValue); // Convert the decimal integer part to an integer
  double fractionalPart =
      decimalValue -
      integerPart; // Calculate the fractional part by subtracting the integer
                   // part from the decimal value

  string resultInt = convertFromDecimalInt(
      integerPart, targetBase); // Convert the integer part to the target base
                                // by calling the convertFromDecimalInt function
  string resultFrac =
      fractionalPart == 0.0
          ? ""
          : "." + convertFromDecimalFraction(
                      fractionalPart,
                      targetBase); // Convert the fractional part to the target
                                   // base by calling the
                                   // convertFromDecimalFraction function

  return resultInt + resultFrac; // Return the result string by concatenating
                                 // the integer and fractional parts
}

// Main Function
int main() {
  // Declare variables for the input number, source base, and target base and
  // ask for user input
  cout << "\nWelcome to the Number Systems Conversion Calculator!" << endl
       << "\nPlease enter the following inputs: " << endl;
  string input_number;
  int sourceBase, targetBase;
  char choice;

  do {
    cout << "\nEnter the number to convert: ";
    cin >> input_number; // Get the input number from the user
    cout << "\nEnter the source base (2 for Binary, 10 for Decimal, 16 for "
            "Hexadecimal): ";
    cin >> sourceBase; // Get the source base from the user
    cout << "\nEnter the target base (2 for Binary, 10 for Decimal, 16 for "
            "Hexadecimal): ";
    cin >> targetBase; // Get the target base from the user

    string result = convert_number(
        input_number, sourceBase,
        targetBase); // Convert the input number to the target base by calling
                     // the convert_number function
    cout << "\nConverted number: " << result
         << endl; // Print the converted number

    cout << "\nDo you want to continue (Y/N)? ";
    cin >> choice; // Get the user's choice to continue or not
  } while (choice == 'y' ||
           choice == 'Y'); // Continue the loop if the user chooses to continue

  // Print a concluding message
  cout << "\nThank you for using the Number Systems Conversion Calculator!"
       << endl;

  return 0;
}