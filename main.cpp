#include<iostream>
#include <memory>
using namespace std;

struct Connection {
	Connection() { cout << "Connection to DB is open\n"; }
	~Connection() { cout << "Connection is closed\n"; }
	void send(int query) {
		if (query < 0) {
			cout << "Unexpected error!\n";
			return;
		}
		cout << "Query complete!\n";
	}
};

void make_query(int query_param) {
	// raw-ptr
	//Connection* conn = new Connection();
	// smart-ptr
	std:unique_ptr<Connection> conn = std::make_unique<Connection>();

	// Ранній вихід із функції
	// Якщо параметр буде дорівнювати нулю то ми виходимо із функції
	// conn залишиться у heap без видалення, як результат -- виток пам'яті

	if (query_param < 0) {
		return;
	}

	conn->send(query_param);

	// Цей delete більше не потрібен, так як його викличить unique_ptr самостійно
	//delete conn;
}

void raw_pointers_example() {
	int value = 10;
	int* ptr = &value;

	cout << *ptr << endl;

	int arr[10] = { 1,2,3,4,5,6,7,8,9,10 };

	cout << arr << endl;
	int* arr_ptr = arr;

	arr_ptr++;

	cout << *arr_ptr << endl;

	int* dynamic_value = new int(10);
	cout << "Dynamic value: " << *dynamic_value << endl;
	*dynamic_value *= 2;
	cout << "Dynamic value(after multiply): " << *dynamic_value << endl;
	delete dynamic_value;
}

void unique_ptr_example() {

	/*
		unique_ptr - це клас розумний покажчик, який дозволяє створити покажчик на ділянку у heap
		Його особливість в тому, що можна створити тільки один покажчик на об'єкт, він не дозволяє створити другий покажчик.
		Ексклюзивне володіння. Один об'єкт у кучі належить тільки одному покажчику. Скопіювати покажчик не можна, тільки переміщення
	*/
	std::unique_ptr<int> p = std::make_unique<int>(10);
	cout << "Addess: " << p << endl;
	cout << "Value: " << *p << endl;
	*p += 10;
	cout << "Updated value: " << *p << endl;

	std::unique_ptr<int> p2 = std::move(p);

	cout << "Addres of p: " << p << endl;
	cout << "Address of p2: " << p2 << endl;

	cout << "Address of p2(get): " << p2.get() << endl;

	// Danger Zone
	// Викликаючи метод release ми можемо отримати сирий покажчик, і управління передається нам
	// Це означає те що нам доведеться вручну його вивільняти з кучі
	int* p3 = p2.release();

	cout << "Address of p2: " << p2 << endl;
	cout << "Address of p3: " << p3 << endl;
	cout << "Value: " << *p3 << endl;
	delete p3;

	// delete, ми не викликаємо, але пам'ять всеодно очищається. Витоку не буде
	// Головна особливість розумних покажчків, що це класи які самостійно управляють пам'ятю. Вони виділяють пам'ять
	// самостійно і видаляють коли більше немає звернень до покажчика у коді
	// Для нас розробників це великий плюс, нас це звільняє від зайвої роботи. 
}

struct User {
	string name;
	shared_ptr<User> bestFriend;

	User(string n) :name(n) {};
	~User() { cout << "\n" << name << " leaved chat\n"; }
};
void shared_ptr_example() {
	std::shared_ptr<int> sh_ptr1 = std::make_shared<int>(10);
	cout << "Address of sh_ptr1: " << sh_ptr1 << endl;
	cout << "Value of sh_ptr1: " << *sh_ptr1 << endl;
	
	std::shared_ptr<int[]> sh_array(new int[10]);

	for (int i = 0;i < 10;i++) {
		sh_array[i] = i + 1;
	}

	for(int i=0;i<10;i++){
		cout << "Item[" << i << "]: " << sh_array[i] << endl;
	}

	cout << "Count of pointers(sh_ptr): " << sh_ptr1.use_count() << endl;
	cout << "Count of pointers(sh_array): " << sh_array.use_count() << endl;

	{
		cout << "---------------------------------------\n";
		cout << "Local place start" << endl;
		std::shared_ptr sh_ptr2 = sh_ptr1;
		cout << "Count of pointers(sh_ptr): " << sh_ptr1.use_count() << endl;
		cout << "Address of sh_ptr2: " << sh_ptr2 << endl;
		cout << "Local place end" << endl;
		cout << "---------------------------------------\n";
	}

	cout << "Count of pointers(sh_ptr): " << sh_ptr1.use_count() << endl;

	std::shared_ptr user1 = std::make_shared<User>("User1");
	std::shared_ptr user2 = std::make_shared<User>("User2");
}

int main() {

	/*
	* Проблеми сирих покажчиків
	- Висячий покажчик - ви видаляєте об'єкт в heap, покажчик досі тримає адресу вже видаленого об'єкту.
	- Подвійне звільнення - два різних покажчика вказують на один і той самий об'єкт у кучі. Якщо один покажчик
		ми вже звільнили, то при спробі очистити другий покажчик програма впаде з помилкою. Не можна видалити видалити
		вже видалену ділянку у кучі.
	- людський фактор - десь забув звільнити
	*/

	//make_query(0); // виток пам'яті
	//make_query(10);

	shared_ptr_example();

	return 0;

}