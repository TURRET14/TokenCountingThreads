#include <windows.h>
#include <thread>
#include <iostream>
#include <string>

class CountTokensClass {
private:
	void CountTokensCPP() {
		unsigned long TokenCount = 0;
		for (int Count = 0; TokenString[Count] != '\0'; Count = Count + 1) {
			if (TokenString[Count] != ' ') {
				if ((Count > 0 && TokenString[Count - 1] == ' ') || (Count == 0)) {
					TokenCount = TokenCount + 1;
				}
			}
		}
		this->TokenCount = TokenCount;
	}

	char* TokenString;
	unsigned long TokenCount = 0;

	std::thread InnerThread;

public:
	void Join() {
		InnerThread.join();
	}

	unsigned long GetResult() {
		return TokenCount;
	}

	CountTokensClass(char* TokenString) : TokenString(TokenString) {
		InnerThread = std::thread(&CountTokensClass::CountTokensCPP, this);
	}
};


DWORD WINAPI CountTokens(LPVOID TokenStringPtr) {
	char* TokenString = (char*)TokenStringPtr;
	unsigned long TokenCount = 0;
	for (int Count = 0; TokenString[Count] != '\0'; Count = Count + 1) {
		if (TokenString[Count] != ' ') {
			if ((Count > 0 && TokenString[Count - 1] == ' ') || (Count == 0)) {
				TokenCount = TokenCount + 1;
			}
		}
	}
	return TokenCount;
}

char* TokenStringGlobal;
unsigned long TokenCountGlobal;

void CountTokensCPP() {
	unsigned long TokenCount = 0;
	for (int Count = 0; TokenStringGlobal[Count] != '\0'; Count = Count + 1) {
		if (TokenStringGlobal[Count] != ' ') {
			if ((Count > 0 && TokenStringGlobal[Count - 1] == ' ') || (Count == 0)) {
				TokenCount = TokenCount + 1;
			}
		}
	}
	TokenCountGlobal = TokenCount;
}

int main() {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	char TokenString[256];
	printf("Введите строку, в которой нужно посчитать лексемы: ");
	scanf_s("%255[^\n]", TokenString, sizeof(TokenString));
	HANDLE Thread = CreateThread(NULL, NULL, CountTokens, &TokenString, NULL, NULL);
	TokenStringGlobal = TokenString;
	std::thread CPPThread = std::thread(CountTokensCPP);

	CountTokensClass Instance = CountTokensClass(TokenString);

	int ALetterCount = 0;
	for (int Count = 0; TokenString[Count] != '\0'; Count = Count + 1) {
		if (TokenString[Count] == 'а' || TokenString[Count] == 'А' || TokenString[Count] == 'a' || TokenString[Count] == 'A') {
			ALetterCount = ALetterCount + 1;
		}
	}

	printf("Количество букв А в строке: %d\n", ALetterCount);

	unsigned long Result = 0;
	WaitForSingleObject(Thread, INFINITE);
	GetExitCodeThread(Thread, &Result);
	printf("Количество лексем в строке: %d\n", Result);
	CPPThread.join();
	printf("Количество лексем в строке (Поток CPP): %d\n", TokenCountGlobal);

	Instance.Join();
	printf("Количество лексем в строке (Поток CPP в классе): %d\n", Instance.GetResult());

	printf("Лексемы:");
	char* Buffer;
	char* Token = strtok_s(TokenString, " ", &Buffer);
	while (Token != NULL) {
		printf("\n");
		printf(Token);
		Token = strtok_s(NULL, " ", &Buffer);
	}
}