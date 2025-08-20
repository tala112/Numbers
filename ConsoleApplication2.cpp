#include <iostream>
using namespace std;


class node {
public: 
	char data;
	node* next;
	node* prev;
	node(int val) : data(val), prev(nullptr),next(nullptr) {}
};

class DLStack {
private:
	node* head;
	int size;
public :

	DLStack() : head(nullptr), size(0) {}

	void push(int val) {
		node* newNode = new node(val);
		if (head == nullptr) {
			head =  newNode;
		}
		else {
			head->prev = newNode;
			newNode->next = head;
			head = newNode;
		}
		size++;
	}

	void pop() {
		if (head == nullptr) return; // Stack is empty
		node* temp = head;
		head = head->next;
		delete temp;
		size--;
	}

	int top() const {
		if (head == nullptr) throw runtime_error("Stack is empty");
		return head->data;
	}

	bool isEmpty() const {
		return size == 0;
	}
	
	int getSize() const {
		return size;
	}
	
	void print() const {
		node* current = head;
		while (current != nullptr) {
			cout << current->data ;
			current = current->next;
		}
		cout << endl;
	}

	~DLStack() {
		while (!isEmpty()) {
			pop();
		}
	}

};

void convertAndDisplay(int number, int base) {
	DLStack stack;
	while (number > 0) {
		int remainder = number % base;
		char digit;
		if (remainder < 10) digit ='0'+remainder;
		else digit= 'A'+(remainder-10); 
		stack.push(digit);
		number /= base;
	}
	cout << "Number in base " << base << ": ";
	stack.print();
	cout << endl;
}

int main() {
	int number;
	cout << "Enter a positive integer: ";
	cin >> number;

	if (number < 0) {
		cout << "Please enter a positive integer." << endl;
		return 1;
	}

	cout << "Choose conversion base:\n";
	cout << "1. Binary\n";
	cout << "2. Octal\n";
	cout << "3. Hexadecimal\n";
	cout << "Enter choice (1-3): ";
	int choice;
	cin >> choice;

	switch (choice) {
	case 1:
		convertAndDisplay(number, 2);
		break;
	case 2:
		convertAndDisplay(number, 8);
		break;
	case 3:
		convertAndDisplay(number, 16);
		break;
	default:
		cout << "Invalid choice." << endl;
	}


	return 0;
}
