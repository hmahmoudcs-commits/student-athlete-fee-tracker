
#include <iostream>
#include <vector>
class Student {
	friend std::ostream& operator<<(std::ostream& o, Student s);
private:
	std::string firstName;
	std::string lastName;
	int grade;
	double totalFees;

public:
	Student(std::string f, std::string l, int g) {
		firstName = f;
		lastName = l;
		grade = g;
		totalFees = 0;
	}

	void operator+=(float f) {
		this->totalFees += f;
	}

	bool operator==(std::string searchLastName) {
		return lastName == searchLastName;
	}

	bool operator==(int searchGrade) {
		return grade == searchGrade;
	}
	

};
std::ostream& operator<<(std::ostream& o, Student s)
{
	o<<"\n"<<s.grade<<" "<<s.firstName<<" "<<s.lastName<<" $"<<s.totalFees;
	return o;
}


class Athlete {
	friend std::ostream& operator<<(std::ostream& o, Athlete a);
private:
	std::string first;
	std::string last;
	std::string sport;
	public:
    static double athleticFee;

	Athlete(std::string f, std::string l, std::string s)
	{
		first = f;
		last = l;
		sport = s;
	}

	bool operator==(std::string spt)
	{
		return this->sport == spt;
	}

};
double Athlete::athleticFee = 125.50;

std::ostream& operator<<(std::ostream& o, Athlete a)
{
	o<< a.sport<<" "<<a.first<<" "<<a.last;
	return o;
}

int displayMenu();
void addStudent(std::vector<Student>& students,	std::vector<Athlete>& athletes);
void displayStudents(std::vector<Student> students);
void displayOneStudent(std::vector<Student> students);
void displayAthletes(std::vector<Athlete> athletes);
void displayStudentsByGrade(std::vector<Student> students);
void displayStudentsBySport(std::vector<Athlete> athletes);
int main()
{

	char another = 'y';
	int menu;
	std::vector<Student> students ;
	std::vector<Athlete> athletes ;

	while( another == 'y' || another == 'Y')
	{
		menu = displayMenu();

		if( menu == 1)
			addStudent(students,athletes);
		else if(menu == 2)
			displayStudents(students);
		else if(menu == 3)
			displayOneStudent(students);
		else if(menu == 4)
			displayAthletes(athletes);
		else if(menu == 5)
			displayStudentsByGrade(students);
		else if(menu == 6)
			displayStudentsBySport(athletes);
		else if(menu ==7)
			break;

		std::cout<<"Would you like to do something else? (Y/N)";
		std::cin>>another;
		while( another != 'y' && another != 'Y' && another != 'N' && another != 'n')
		{
			std::cout<<"Must be (Y/N)\n";
			std::cin.clear();
			std::cin.ignore(1000,'\n');
			std::cout<<"Would you like to do something else? (Y/N)";
			std::cin>>another;
		}
	}





	return 0;
}

int displayMenu()
{
	int thing;
	std::cout<<"Please choose from the following menu:\n";
	std::cout<<"1: Add student\n";
	std::cout<<"2: Print a list of enrolled students\n";
	std::cout<<"3: Print a list of students by last name\n";
	std::cout<<"4: Print a list of students who play sports\n";
	std::cout<<"5: Print a list of students by grade\n";
	std::cout<<"6: Print a list of students by sport\n";
	std::cout<< "7: Exit program\n";
	std::cin>>thing;

	while( thing < 1 || thing > 7) {
		std::cout<<"Must be between 1-7\n";
		std::cin.clear();
		std::cin.ignore(1000,'\n');
		std::cout<<"Please choose from the following menu:\n";
		std::cout<<"1: Add student\n";
		std::cout<<"2: Print a list of enrolled students\n";
		std::cout<<"3: Print a list of students by last name\n";
		std::cout<<"4: Print a list of students who play sports\n";
		std::cout<<"5: Print a list of students by grade\n";
		std::cout<<"6: Print a list of students by sport\n";
		std::cout<< "7: Exit program\n";
		std::cin>>thing;
	}


	return thing;

}

void addStudent(std::vector<Student>& students,	std::vector<Athlete>& athletes)
{
	std::string first;
	std::string last;
	std::string play;
	int grade;
	char choice;
	char more = 'y';
	std::cout << "Enter first name: ";
	std::cin.ignore(1000,'\n');
	std::cin >> first;

	std::cout << "Enter last name: ";
	std::cin.ignore(1000,'\n');
	std::cin >> last;

	std::cout << "Enter grade: ";
	std::cin >> grade;
	while( grade < 9 || grade > 12 ) {
		std::cout<<"Must be between 9-12\n";
		std::cin.clear();
		std::cin.ignore(1000,'\n');
		std::cout << "Enter grade: ";
		std::cin >> grade;
	}

	Student s(first, last, grade);


	std::cout<<"Does the student play a sport? (Y/N)";
	std::cin.ignore(1000,'\n');
	std::cin>>choice;
	while( choice != 'y' && choice != 'Y' &&choice != 'N' && choice != 'n')
	{
		std::cout<<"Must be (Y/N)\n";
		std::cin.clear();
		std::cin.ignore(1000,'\n');
		std::cout<<"Does the student play a sport? (Y/N)";
		std::cin.ignore(1000,'\n');
		std::cin>>choice;
	}

	while( choice =='Y'|| choice =='y')
	{
		std::cout<<"What sport does the student play?\n";
		std::cin.ignore(1000,'\n');
		getline(std::cin,play);
		Athlete a(first, last, play);
		athletes.push_back(a);
		s += Athlete::athleticFee;

		std::cout<<"Does the student play another sport?";
		std::cin.ignore(1000,'\n');
		std::cin>>choice;

		while( choice != 'y' && choice != 'Y' &&choice != 'N' && choice != 'n')
		{
			std::cout<<"Must be (Y/N)\n";
			std::cin.clear();
			std::cin.ignore(1000,'\n');
			std::cout<<"Does the student play more sports? (Y/N)";
			std::cin>>choice;
		}



	}
	students.push_back(s);
}

void displayStudents(std::vector<Student> students)
{
	for( int x = 0; x < students.size(); x++)
	{
		std::cout<<students[x]<<"\n";
	}
}
void displayOneStudent(std::vector<Student> students)
{
	std::string last;

	std::cout<<"What is the last name of the student?\n";
	std::cin.ignore(1000,'\n');
	getline(std::cin, last);

	for( int x = 0; x < students.size(); x++)
	{
		if( students[x] == last)
		{
			std::cout<<students[x]<<"\n";
		}

	}

}

void displayAthletes(std::vector<Athlete> athletes)
{
	for( int x = 0; x < athletes.size(); x++)
	{
		std::cout<<athletes[x]<<"\n";
	}
}

void displayStudentsByGrade(std::vector<Student> students)
{
	int grade;

	std::cout<<"What grade would you like to see?\n";
	std::cin>>grade;

	for( int x = 0; x < students.size(); x++)
	{
		if( students[x] == grade)
		{
			std::cout<<students[x]<<"\n";
		}

	}

}

void displayStudentsBySport(std::vector<Athlete> athletes)
{
	std::string sport;

	std::cout<<"What sport would you like to see?\n";
	getline(std::cin, sport);

	for( int x = 0; x < athletes.size(); x++)
	{
		if( athletes[x] == sport)
		{
			std::cout<<athletes[x]<<"\n";
		}

	}
}