#include <iostream>
#include <cmath>
#include <ctime>
#include <cstdlib>
#include <string>
using namespace std;

void showPopulation(int day, int susceptible, int infected, int recovered); 
void simulateDay(); 
bool checkPopulation(int susceptible, int infected, int recovered); 
void showHistory();
void deleteHistoryRecord();
void showRecord(int i); 
void modifyHistoryRecord();
void randomlySimulateDays();

bool convertToInteger(const string& text, int& result);
bool convertToDouble(const string& text, double& result);
int readInteger(const string& prompt);
double readDouble(const string& prompt);

const int GROUPS = 3;
const int MAX_HISTORY_RECORDS = 100;

int populationHistory[MAX_HISTORY_RECORDS + 1][GROUPS] = {};
int dailyNewInfections[MAX_HISTORY_RECORDS] = {};
int dailyRecoveries[MAX_HISTORY_RECORDS] = {};

int populationBeforeHistory[MAX_HISTORY_RECORDS][GROUPS] = {};
int historyDay[MAX_HISTORY_RECORDS] = {};
double infectionRateHistory[MAX_HISTORY_RECORDS] = {};
double recoveryRateHistory[MAX_HISTORY_RECORDS] = {};

// zmienne globalne stanu populacji
int susceptible = 80;
int infected = 10;
int recovered = 10;

int day = 0;
int historyCount = 0; 

// parametry modelu
double infectionRate = 0.20; 
double recoveryRate = 0.10; 

	
int main() {

	srand(static_cast<unsigned int>(time(0)));
	// stan początkowy epidemii
	populationHistory[0][0] = susceptible;
	populationHistory[0][1] = infected;
	populationHistory[0][2] = recovered;

	int choice;
	bool running = true;


	while (running) {
		
		showPopulation(day, susceptible, infected, recovered); // wyświetlanie populacji przed menu (krok 3)

		cout << "=== Epidemic Simulator ===" << endl;
		cout << "1. Simulate next day " << endl;
		cout << "2. Change model parameters " << endl;
		cout << "3. Show simulation history " << endl;
		cout << "4. Delete a history record " << endl;
		cout << "5. Modify a history record " << endl;
		cout << "6. Randomly simulate days " << endl;
		cout << "-1. Exit " << endl;
		
		choice = readInteger("Your choice: ");
		cout << endl;

		switch (choice) {
		case 1: {

			if (historyCount < MAX_HISTORY_RECORDS) {

				populationBeforeHistory[historyCount][0] = susceptible;
				populationBeforeHistory[historyCount][1] = infected;
				populationBeforeHistory[historyCount][2] = recovered;
			}
			simulateDay();

			if (!checkPopulation(susceptible, infected, recovered)) {
				running = false;
			}

			else {

				if (historyCount < MAX_HISTORY_RECORDS) {


				populationHistory[historyCount + 1][0] = susceptible;
				populationHistory[historyCount + 1][1] = infected;
				populationHistory[historyCount + 1][2] = recovered;

				historyDay[historyCount] = day;

				infectionRateHistory[historyCount] = infectionRate;
				recoveryRateHistory[historyCount] = recoveryRate;

				historyCount++;
			}
			   else {
			   cout << "WARNING: History is full. " << endl;
			   }
		       }
		
		break;
		}
		case 2: { // zmiana parametrów modelu
			double NewInfectionRate, NewRecoveryRate;

			NewInfectionRate = readDouble("Change the infection rate, choose from the rage from 0.00 to 1.00: ");
			NewRecoveryRate = readDouble("Change the recovery rate, chose from the rage from 0.00 to 1.00: ");
			
			if (NewInfectionRate >= 0.00 && NewInfectionRate <= 1.00 && NewRecoveryRate >= 0.00 && NewRecoveryRate <= 1.00) {
				infectionRate = NewInfectionRate;
				recoveryRate = NewRecoveryRate;
				cout << "Your parameters have been successfully updated" << endl;
			}
			else {
				cout << "Error: Invalid values! Paremeters remain unchanged. " << endl;
			}
			cout << endl;
			break;
		}

		case 3: {
			showHistory();
		    break;
		}
		case 4: {
			deleteHistoryRecord();
			break;
		}
		case 5: {
			modifyHistoryRecord();
			break;
		}
		case 6: {
			randomlySimulateDays();
			break;
		}

		case -1: { // kontrolowane zakończenie programu
			cout << "Exiting simutator. Bye :)" << endl;

			running = false;
			break;
		}
		default: {
			cout << "Error: invalid command. please try again." << endl;
			break;
		}
    }
}
return 0;
}

 
void showPopulation(int day, int susceptible, int infected, int recovered) { // definicja funkcji showPopulation

	cout << "Day: " << day << endl;
	cout << "Susceptible: " << susceptible << endl;
	cout << "Infected: " << infected << endl;
	cout << "Recovered: " << recovered << endl;
	cout << "Total: " << susceptible + infected + recovered << endl;
	cout << endl;
}

void simulateDay() {
	
	int InfectedAtStart = infected;

	int NewInfected = static_cast<int>(floor(InfectedAtStart *  infectionRate));
	int NewRecovered = static_cast<int>(floor(InfectedAtStart * recoveryRate));

	if (NewInfected > susceptible) {
		NewInfected = susceptible;
	}
	if (NewRecovered > InfectedAtStart) {
		NewRecovered = InfectedAtStart;
	}
	susceptible = susceptible - NewInfected;
	infected = infected + NewInfected - NewRecovered;
	recovered = recovered + NewRecovered;

	day++;

	dailyNewInfections[day - 1] = NewInfected;
	dailyRecoveries[day - 1] = NewRecovered;

	cout << "*** Simulated day " << day << " ***" << endl;
}

bool checkPopulation(int susceptible, int infected, int recovered) {
	if (susceptible >= 0 && infected >= 0 && recovered >= 0 && (susceptible + infected + recovered == 100)) {
		return true;
	}
	else {
		cout << "Error. Something is wrong with your population. " << endl;
		return false;
	}
} 
void showRecord(int i) {
	
	if (i > 0) {
		cout << "No. " << i << endl;
		cout << "Day: " << historyDay[i - 1] << endl;
	}
	else {
		cout << "Day: 0" << endl;
	}
	cout << "Susceptible: " << populationHistory[i][0] << endl;
	cout << "Infected: " << populationHistory[i][1] << endl;
	cout << "Recovered: " << populationHistory[i][2] << endl;
}
void showHistory() {
	int filterChoice;

	cout << "=== History filter ===" << endl;
	cout << "1. Days with new infections" << endl;
	cout << "2. Days with recoveries" << endl;
	cout << "3. Days without any changes" << endl;
	cout << "4. Show all history" << endl;

	filterChoice = readInteger("Your choice: ");

	switch (filterChoice) {
	case 1: {

		bool found = false;

		for (int i = 1; i <= historyCount; i++) {

			if (dailyNewInfections[i - 1] > 0) {

				found = true;

				showRecord(i);

				cout << "New infections: " << dailyNewInfections[i - 1] << endl;

				cout << endl;
			}
		}

		if (!found) {
			cout << "No data for the selected filter. " << endl;
		}
		break;
	}
	case 2: {

		bool found = false;

		for (int i = 1; i <= historyCount; i++) {

			if (dailyRecoveries[i - 1] > 0) {

				found = true;

				showRecord(i);

				cout << "New recoveries: " << dailyRecoveries[i - 1] << endl;

				cout << endl;
			}
		}
		if (!found) {
			cout << "No data for the selected filter. " << endl;
		}
		break;
	}
	case 3: {

		bool found = false;

		for (int i = 1; i <= historyCount; i++) {

			if (dailyNewInfections[i - 1] == 0 && dailyRecoveries[i - 1] == 0) {

				found = true;

				showRecord(i);

				cout << endl;
			}
		}
		if (!found) {
			cout << "No data for the selected filter. " << endl;
		}
		break;
	}
	case 4: {

		for (int i = 0; i <= historyCount; i++) {

			showRecord(i);

			if (i == 0) {
				cout << "New infections: - " << endl;
				cout << "New recoveries: - " << endl;
				cout << "Infection rate: - " << endl;
				cout << "Recovery rate: - " << endl;
			}
			else {
				cout << "New infections: " << dailyNewInfections[i - 1] << endl;
				cout << "New recoveries: " << dailyRecoveries[i - 1] << endl;
				cout << "Infection rate: " << infectionRateHistory[i - 1] << endl;
				cout << "Recovery rate: " << recoveryRateHistory[i - 1] << endl;
			}
			cout << endl;
		}
		break;
	}
	default: {
		cout << "Invaild filter choice! " << endl;
		break;
	}
	}
}

void deleteHistoryRecord() {
	int record;

	showHistory();

	if (historyCount == 0) {
		cout << "There are no records to delate. " << endl;
		return;
	}
	cout << "Enter record number to delate: ";

	do {
		record = readInteger("Enter record number to delate: ");

		if (record <= 0 || record > historyCount) {
			cout << "Invalid record number. Try again. " << endl;
			
		}

	} while (record <= 0 || record > historyCount);

	for (int i = record; i < historyCount; i++) {
		
		populationHistory[i][0] = populationHistory[i + 1][0];
		populationHistory[i][1] = populationHistory[i + 1][1];
		populationHistory[i][2] = populationHistory[i + 1][2];

		dailyNewInfections[i - 1] = dailyNewInfections[i];
		dailyRecoveries[i - 1] = dailyRecoveries[i];

		historyDay[i - 1] = historyDay[i];

		infectionRateHistory[i - 1] = infectionRateHistory[i];
		recoveryRateHistory[i - 1] = recoveryRateHistory[i];

		populationBeforeHistory[i - 1][0] = populationBeforeHistory[i][0];
		populationBeforeHistory[i - 1][1] = populationBeforeHistory[i][1];
		populationBeforeHistory[i - 1][2] = populationBeforeHistory[i][2];
	}
	historyCount--;
	cout << "Record deleted successfully. " << endl;
	 
}

void modifyHistoryRecord() {

	int record;

	if (historyCount == 0) {
		cout << "There are no records to modify. " << endl;
		return;
	}
	showHistory();

	do {
		record = readInteger("Enter record number to modify: ");

		if (record <= 0 || record > historyCount) {
			cout << "Invalid record number. Try again. " << endl;
		}
	} while (record <= 0 || record > historyCount);

	double newInfectionRate;
	double newRecoveryRate;
	
	do{
		newInfectionRate = readDouble("Enter new infection rate: ");
		newRecoveryRate = readDouble("Enter new  recpvery rate: ");

	if (newInfectionRate < 0.0 || newInfectionRate > 1.0 || newRecoveryRate < 0.0 || newRecoveryRate > 1.0) {
    cout << "Invalid rates. Try again. " << endl;
	}
		
	} while (newInfectionRate < 0.0 || newInfectionRate > 1.0 || newRecoveryRate < 0.0 || newRecoveryRate > 1.0);

	int oldSusceptible = populationBeforeHistory[record - 1][0];
	int oldInfected = populationBeforeHistory[record - 1][1];
	int oldRecovered = populationBeforeHistory[record - 1][2];

	int newInfected = static_cast<int>(floor(oldInfected * newInfectionRate));
	int newRecovered = static_cast<int>(floor(oldInfected * newRecoveryRate));

	if (newInfected > oldSusceptible) {
		newInfected = oldSusceptible;
	}
	if (newRecovered > oldInfected) {
		newRecovered = oldInfected;
	}

	int newSusceptible = oldSusceptible - newInfected;
	int newCurrentInfected = oldInfected + newInfected - newRecovered;
	int newCurrentRecovered = oldRecovered + newRecovered;

	populationHistory[record][0] = newSusceptible;
	populationHistory[record][1] = newCurrentInfected;
	populationHistory[record][2] = newCurrentRecovered;

	dailyNewInfections[record - 1] = newInfected;
	dailyRecoveries[record - 1] = newRecovered;

	infectionRateHistory[record - 1] = newInfectionRate;
	recoveryRateHistory[record - 1] = newRecoveryRate;

	cout << "Record modified successfully." << endl;
}
void randomlySimulateDays() {
	int daysToGenerate;

	double oldInfectionRate = infectionRate;
	double oldRecoveryRate = recoveryRate;

	do {
		daysToGenerate = readInteger("How many random days do you want to stimulate? ");

		if (daysToGenerate <= 0) {
			cout << "Enter a positive number." << endl;
		}
	} while (daysToGenerate <= 0);

	int freeSlots = MAX_HISTORY_RECORDS - historyCount;

	if (freeSlots == 0) {
		cout << "History is full. " << endl;
		return;
	}

	if (daysToGenerate > freeSlots) {

		string answer;

		cout << "There is not enough space in history. " << endl;

		do {
			cout << "Generate only the available number of days (y/n): ";
			getline(cin, answer);

			if (answer != "y" && answer != "n") {
				cout << "Invalid choice try again. " << endl;
			}

		} while (answer != "y" && answer != "n");

		if (answer == "n") {
			return;
		}
		if (answer == "y") {
			daysToGenerate = freeSlots;
		}
	}

	for (int i = 0; i < daysToGenerate; i++) {
		int randomPercentInfection = rand() % 101; // rand() % 101 ogranicza wynik do wartości 0 - 100
		int randomPercentRecovery = rand() % 101;

		infectionRate = static_cast<double>(randomPercentInfection) / 100.0; // zamienia procentu na współczynnik
		recoveryRate = static_cast<double>(randomPercentRecovery) / 100.0;

		// zapis stanu populacji przed wykonaniem kolejnego dnia symulacji
		// zapis ten będzie potrzeby do modyfikacji rekordu historii
		populationBeforeHistory[historyCount][0] = susceptible;
		populationBeforeHistory[historyCount][1] = infected;
		populationBeforeHistory[historyCount][2] = recovered;

		simulateDay();

		if (!checkPopulation(susceptible, infected, recovered)) {
			return;
		}
		// zapis nowego stanu populacji po wykonaniu symulacji danego dnia do historii
		populationHistory[historyCount + 1][0] = susceptible;
		populationHistory[historyCount + 1][1] = infected;
		populationHistory[historyCount + 1][2] = recovered;

		historyDay[historyCount] = day;

		infectionRateHistory[historyCount] = infectionRate;
		recoveryRateHistory[historyCount] = recoveryRate;

		historyCount++;
	}

	infectionRate = oldInfectionRate;
	recoveryRate = oldRecoveryRate;
}

	bool convertToInteger(const string& text, int& result) {

		try {
			size_t pos = 0;

			int value = stoi(text, &pos);

			if (pos != text.length()) {
				return false;

			}
			result = value;
			return true;
		}
		catch (...) {
			return false;
		}
	}

	bool convertToDouble(const string& text, double& result) {

		try {
			size_t pos = 0;

			double value = stod(text, &pos);

			if (pos!= text.length()) {
				return false;
			}

			if (!isfinite(value)) {
				return false;
			}
			result = value;
			return true;
		}
		catch (...) {
			return true;
		}
	}
	int readInteger(const string& prompt) {

		string text;
		int result;

		while (true) {

			cout << prompt;
			getline(cin, text);

			if (convertToInteger(text, result)) {
				return result;
			}
			cout << "This is not a valid number. Please try again." << endl;
		}
	}
	double readDouble(const string& prompt) {

		string text;
		double result;

		while (true) {

			cout << prompt;
			getline(cin, text);

			if (convertToDouble(text, result)) {
				return result;
			}
			cout << "Invalid number. Try again." << endl;
		}
	}
