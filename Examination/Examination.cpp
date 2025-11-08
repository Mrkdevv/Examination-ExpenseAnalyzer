#include <iostream>
#include <string>
#include <fstream>

using namespace std;

struct Day
{
	string date;
	double *expenses;
	double total;
};

void input_information(Day *days, int expenses_list[31][5], int number_of_day, int number_of_categories)
{
	string* categories = new string[number_of_categories];
	for (int i = 0; i < number_of_categories; i++)
	{
		cout << "Enter a name of " << i + 1 << " category: ";
		cin >> categories[i];
	}

	for (int j = 0; j < number_of_day; j++)
	{
		cout << "Day #" << j + 1 << endl;
		cout << "Enter a date: | (yyyy-mm-dd) ";
		cin >> days[j].date;

		days[j].expenses = new double[number_of_categories];
		days[j].total = 0;

		for (int k = 0; k < number_of_categories; k++)
		{
			double value;
			do
			{
				cout << "Enter a expenses for " << categories[k] << " category | (from 0-10000) | : ";
				cin >> value;

				if (value < 0 || value > 10000)
				{
					cout << "Erorr enter a value between 0 and 10000" << endl;
				}
			} while (value < 0 || value > 10000);
			days[j].expenses[k] = value;
			expenses_list[j][k] = value;
		}
	}
	delete[] categories;
}

void sum_total_for_one_day(Day &day, int number_of_categories) {
	double sum = 0;
	for (int l = 0; l < number_of_categories; l++) {
		sum += day.expenses[l];
	}
	day.total = sum;
};

void sum_for_all_days(Day* days, int number_of_day , int number_of_categories)
{
	for (int n = 0; n < number_of_day; n++)
	{
		sum_total_for_one_day(days[n], number_of_categories);
	}

}
void Three_max_day(Day *days , int number_of_day)
{

	if (number_of_day < 3) {
		cout << "Not enough days to calculate top 3 results." << endl;
	}

	int index_first = 0;
	int index_second = 1;
	int index_third = 2;

	if (days[index_first].total > days[index_second].total) {
		swap(index_first, index_second);
	}
	if (days[index_second].total > days[index_third].total) {
		swap(index_second, index_third);
	}
	if (days[index_third].total > days[index_first].total) {
		swap(index_first, index_third);
	}

	for (int i = 3; i < number_of_day; i++)
	{
		if (days[i].total > days[index_first].total)
		{
			index_third = index_second;
			index_second = index_first;
			index_first = i;
		}
		else if (days[i].total > days[index_second].total)
		{
			index_third = index_second;
			index_second = i;
		}
		else if (days[i].total > days[index_third].total)	
		{
			index_third = i;
		}
	}	
	cout << "Three days with maximum expenses:" << endl;
	cout << days[index_first].date << " <> " << days[index_first].total << endl;
	cout << days[index_second].date << " <> " << days[index_second].total << endl;
	cout << days[index_third].date << " <> " << days[index_third].total << endl;
}

void Three_min_day(Day* days, int number_of_day)
{
	if (number_of_day < 3) {
		cout << "Not enough days to calculate top 3 results.";
	}

	int index_first = 0;
	int index_second = 1;
	int index_third = 2;

	if (days[index_first].total > days[index_second].total) {
		swap(index_first, index_second);
	}
	if (days[index_second].total > days[index_third].total) {
		swap(index_second, index_third);
	}
	if (days[index_third].total > days[index_second].total) {
		swap(index_third, index_second);
	}

	for (int i = 3; i < number_of_day; i++)
	{
		if (days[i].total < days[index_third].total)
		{
			if (days[i].total < days[index_first].total)
			{
				index_third = index_second;
				index_second = index_first;
				index_first = i;
			}
			else if (days[i].total < days[index_second].total)
			{
				index_third = index_second;
				index_second = i;
			}
			else
			{
				index_third = i;
			}
		}
	}
	cout << "Three days with minimum expenses:" << endl;
	cout << days[index_first].date << " <> " << days[index_first].total << endl;
	cout << days[index_second].date << " <> " << days[index_second].total << endl;
	cout << days[index_third].date << " <> " << days[index_third].total << endl;
}
double average_expenses(Day *days , int number_of_day)
{
	double total_sum = 0;
	for (int i = 0; i < number_of_day; i++)
	{
		total_sum += days[i].total;
	}
	double average = total_sum / number_of_day;
	return average;

}
 void days_expenses_under_average(Day* days, int number_of_day , double average)
{
	bool days_und_avg = false;
	for (int i = 0; i < number_of_day; i++)
	{
		if (days[i].total < average)
		{
			cout << days[i].date << " — " << days[i].total << endl;
			days_und_avg = true;
		}
	}
	if (!days_und_avg)
	{
		cout << "No days expense under avg!" << endl;
	}
}
int menu()
{
	int choose;
	cout << "|-----------------EXAM PROGRAM-------------------|" << endl;
	cout << "made by Mark" << endl;
	cout << "CHOOSE WHAT YOU WANT TO SEE" << endl;
	cout << "1) Total amount spent" << endl;
	cout << "2) Three days of maximum expense" << endl;
	cout << "3) Three days with minimal expense" << endl;
	cout << "4) Average expense" << endl;
	cout << "5) Days where expense under an average" << endl;
	cout << "6) Exit" << endl;

	do {
		cout << "Choose | (1-6) |" << endl;
		cout << "--> ";
		cin >> choose;

		if (choose < 1 || choose > 6) {
			cout << "Error! Please enter a number between 1 and 6." << endl;
		}
	} while (choose < 1 || choose > 6);

	return choose;
}


int main() {
	Day days[31];
	int expenses_list[31][5];

	int number_of_day;
	cout << "Enter a number of days | (31 max) | you want to analize: ";
	cin >> number_of_day;
	if (number_of_day > 31)
	{
		cout << "Error! number of day set to 31" << endl;
		number_of_day = 31;
	}

	int number_of_categories;
	cout << "Enter a quantity of categories | (max 5) |: ";
	cin >> number_of_categories;
	if (number_of_categories > 5)
	{
		cout << "Error! number of category set to 5" << endl;
		number_of_categories = 5;
	}

	input_information(days, expenses_list, number_of_day , number_of_categories);
	sum_for_all_days(days, number_of_day, number_of_categories);

	int choice;
	do {
		choice = menu();
		switch (choice) {
		case 1:
			cout << "\nTotal amount spent: " << average_expenses(days, number_of_day) * number_of_day << endl;
			break;
		case 2:
			Three_max_day(days, number_of_day);
			break;
		case 3:
			Three_min_day(days, number_of_day);
			break;
		case 4:
			cout << "\nAverage expense: " << average_expenses(days, number_of_day) << endl;
			break;
		case 5:
			days_expenses_under_average(days, number_of_day, average_expenses(days, number_of_day));
			break;
		case 6:
			cout << "Bye...";
			break;
		}
	} while (choice != 6);


	for (int m = 0; m < number_of_day; m++) {
		delete[] days[m].expenses;
	}
}