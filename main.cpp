#include<iostream>
using namespace std;

#pragma region SingleInheritance

class Animal {};

class Cat : public Animal {};


class Human {
	// private - закриває доступ до даних класу(методи, поля), все що під private доступно тільки у класі. Навіть при наслідуванні
	//доступу немає. Для того щоб дати доступ дочірньому класу до цих даних необхідно їх писати під protcted.
	//protected працює майже так само як і private, різниця лише в томщу що protected надає дочірньому класу доступ до своїх даних
protected:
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
	Human(string surname, string name, string patronimic, int age, string gender)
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

class Worker : public Human {};

class Student : public Human {
	string _group;
	string _faculty;
	string _phoneNumber;
	//void test() {
	//	cout << "Name: " << _name << endl;
	//}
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


	void setGroup(string value) {
		_group = value;
	}
	void setFaculty(string value) {
		_faculty = value;
	}
	void setPhoneNumber(string value) {
		_phoneNumber = value;
	}
	string getGroup() {
		return _group;
	}
	string getFaculty() {
		return _faculty;
	}
	string getPhoneNumber() {
		return _phoneNumber;
	}

	// Є можливість перевантажити поведінку батьківського методу. Для чого це потрібно? Наприклад адптувати роботу цього метода
	//під нові дані розширеного класу.

	void print() {
		//але є проблема, якщо перевантажуєте метод, стара реалізація більше не працює
		//що робити якщо стара реалізація також потрібно? Просто викличіть її, а саме базову реалізацію
		// Base::method(<params>);
		Human::print();
		cout << "--------------------------------------\n";
		cout << "Group -> " << getGroup() << endl;
		cout << "Faculty -> " << getFaculty() << endl;
		cout << "Phone -> " << getPhoneNumber() << endl;
		cout << "--------------------------------------\n";
	}

};

void use_single_extend_example() {
	Student s = Student("Johnson", "Dave", "Jack", 50, "male");
	//s.setName("Petro");
	s.print();
	s.getName();
}
#pragma endregion

#pragma region MultiplyInheritnace

class Phone {
public:
	void call(const string& number) {
		cout << "Call to: " << number << "\n";
	}
};

class Camera {
public:
	void takePhoto() {
		cout << "New photo\n";
	}
};

class Smartphone : public Phone, public Camera {
public:
	void browseInternet() {
		cout << "Open google Chrome\n";
	}
};

void multiply_extend_example() {
	Smartphone s;
	s.browseInternet();
	s.call("+380 077 777 7777");
	s.takePhoto();
}

#pragma endregion



#pragma region DiamondProblem

class A {
public:
	int data = 10;
	void show() { cout << data << endl; }
};

class B : public A {};
class C : public A {};

class D : public B, public C {};

void diamond_problem_example() {
	D obj;
	obj.C::show();

	obj.C::data = 30;
	obj.B::data = 20;
	
	cout << obj.B::data << endl;
	cout << obj.C::data << endl;
}
#pragma endregion






int main() {

	diamond_problem_example();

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
	* faculty
	* phonenumber
	*/

	/*
	Успадкування(Inheritance) - це один із ключових принципів ООП. Дозволяє створити новий клас на основі існуючого.
	Клас на основі якого створюється новий, називається батьківським(базовим). Клас який був створений на основі існуючого, називається
	дочірнім.
	Дочірній клас, отримує усі поля та методи батьківського класу(Конструктори, Деструктор)
	Ми також можемо росширювати поведінку дочірнього класу, додавати нові методи, додавати нові поля.
	*/
}