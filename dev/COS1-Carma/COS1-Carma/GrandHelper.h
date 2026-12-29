#pragma once
#include <iostream>
#include <cstdlib>
#include <string>
#include <iomanip>


class GrandHelper {
public:

	static bool IntegerValidation(const char* str);
	
	static void PrintIntegerBinary(const int* num);

	static void BubbleSort(int* arr, int size);

    static void ClearConsoleWindow();

	static int RandomNumberGenerator(int min, int max);

	// Console Class Helpers 

	// Reads a full line of text and keeps repeating until a non-empty text is entered.
	static std::string UserInputString(std::string prompt = "", bool allowEmpty = false);

	// Reads valid int input from the user, clearing bad inputs and trailing newline characters
	static int UserInputInteger(std::string prompt = "");

	// Personal: Reads valid integer within [min, max], repeating until the input is inside bounds.
	static int UserInputInteger(std::string prompt, int min, int max);

	// Personal : Prints a blank new line takes no arguments
	static void WriteLine();

	// Placeholder for terminal style operations
	static void ChangeBackgroundColor();

	static void ChangeForegroundColor();

	static void SetColor(int colorCode);

	template <typename T>
	static void Write(T item);

	template <typename T>
	static void Write(T item, int width);


	// Prints any data type and moves it to a new line.
	template <typename T>
	static void WriteLine(T item);

	template <typename T>
	static void WriteLine(T item, int width);

	// for specialized text
	static void WriteColor(std::string text, int colorCode, int width = 0);

};  

template <typename T>
void GrandHelper::Write(T item) {

	std::cout << item;
}

template <typename T>
void GrandHelper::Write(T item, int width) {

	std::cout << std::left << std::setw(width) << item;
}


// Prints any data type and moves it to a new line.
template <typename T>
void GrandHelper::WriteLine(T item) {

	std::cout << item << std::endl;
}
template <typename T>
void GrandHelper::WriteLine(T item, int width) {

	std::cout << std::left << std::setw(width) << item;
}
