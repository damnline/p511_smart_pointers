#include<iostream>
using namespace std;

class Human {
private:
	string _surname;
	string _name;
	string _patronimic;
	int _age;
	string _gender;
public:
	Human() {
		_age = 0;
		cout << "Human created\n"; 
	}
	Human(string surname, string name, string patronimic,int age, string gender)
		: _surname(surname),
		_name(name),
		_patronimic(patronimic),
		_age(age),
		_gender(gender) {
		cout << "Human created(param constructor)\n";
	}
	~Human() { cout << "Human released\n"; }

	void setSurname(string value) {
		_surname = value;
	}
	void setName(string value) {
		_name = value;
	}
	void setPatronimic(string value) {
		_patronimic = value;
	}
	void setAge(int value) {
		_age = value;
	}
	void setGender(string value) {
		_gender = value;
	}

	string getSurname() {
		return _surname;
	}
	string getName() {
		return _name;
	}
	string getPatronimic() {
		return _patronimic;
	}
	int getAge() {
		return _age;
	}
	string getGender() {
		return _gender;
	}

	void print() {
		cout << "--------------------------------------\n";
		cout << "Name -> " << getName() << endl;
		cout << "Surname -> " << getSurname() << endl;
		cout << "Patronimic -> " << getPatronimic() << endl;
		cout << "Age -> " << getAge() << endl;
		cout << "Gender -> " << getGender() << endl;
		cout << "--------------------------------------\n";
	}
};

class Student : public Human {
public:
	/* В С++ дочірній клас не отримує конструктори одразу, тобто зробивши наслудвання і не прописуючи нічого
		в дочірньому класі, викликати батьківській конструктор з параметрами можливості немає, для того щоб таку можливість отримати
		необхідно прописати конструктори в дочірньому класі з такими ж самими параметрами як і у батьківського і викликати батьківський
		конструктор. В старих стандартах робимо саме так
	*/
	//Student():Human(){
	//	cout << "Student created";
	//}
	//Student(string surname, string name, string patronimic, int age, string gender)
	//	:Human(surname, name, patronimic, age, gender){}
	//~Student() { cout << "Student released"; }

	/*У новому стандарті це можна зробити значно простіше. Цією інструкцією, ми вказуємо компілятору
	щоб він надав всі конструктори батьківського класу дочірньому*/
	using Human::Human;
};

int main() {

	Student s = Student("Johnson", "Dave", "Jack", 50, "male");
	//s.setName("Petro");
	s.print();

	/* Human:
	* surname
	* name
	* patronimic
	* age
	* gender
	*/

	/*Student
	* surname
	* name
	* patronimic
	* age
	* gender
	* group
	* faculcy
	* phonenumber
	*/

	/*
	Успадкування(Inheritance) - це один із ключових принципів ООП. Дозволяє створити новий клас на основі існуючого.
	Клас на основі якого створюється новий, називається батьківським. Клас який був створений на основі існуючого, називається
	дочірнім.
	Дочірній клас, отримує усі поля та методи батьківського класу(Конструктори, Деструктор)
	*/
}