#include <iostream>
#include <string>
using namespace std;


/// Abstract Class : [Delivery] 
class Delivery {
	string deliveryId;
	double baseFee;
public:
	Delivery(){
		deliveryId = "Unknown";
		baseFee = 0.0;
	}
	Delivery(string deliveryId, double baseFee) {

		this->deliveryId = deliveryId;
		this->baseFee = baseFee;
	}
	string getDeliveryId() {
		return deliveryId;
	}
	void setBaseFee(double baseFee) {
		this->baseFee = baseFee;
	}
	double getBaseFee() {
		return baseFee;
	}
	virtual double calculateDeliveryCost(double weight) = 0;
	virtual void showDeliveryInfo() {

		cout << "Delivery Id : " << deliveryId << endl;
		cout << "The base Fee : " << baseFee << " $" << endl;
	}
};


/// Child Class : [StandardDelivery] 
class StandardDelivery :public Delivery {
	int estimatedDays;
public:
	StandardDelivery(string deliveryId, double baseFee, int estimatedDays):Delivery(deliveryId, baseFee) {
		this->estimatedDays = estimatedDays;
	}
	double calculateDeliveryCost(double weight) override {
		return getBaseFee() + (weight * 10);
	}
	void showDeliveryInfo() override {
		cout << "## Standard Delivery Details :" << endl<< endl;
		Delivery::showDeliveryInfo();
		cout << "Estimated Days : " << estimatedDays << " day" << endl << endl;
	}

};


/// Child Class : [ExpressDelivery] 
class ExpressDelivery :public Delivery {
	bool sameDayAvailable;
public:
	ExpressDelivery(string deliveryId, double baseFee, bool sameDayAvailable) :Delivery(deliveryId, baseFee) {
		this->sameDayAvailable = sameDayAvailable;
	}
	double calculateDeliveryCost(double weight) override {
		return getBaseFee() + (weight * 20);
	}
	void showDeliveryInfo() override {
		cout << "## Express Delivery Details :" << endl<< endl;
		Delivery::showDeliveryInfo();
		if (sameDayAvailable)
		{
			cout << "Delivering in same day is : Available " << endl;
		}
		else
		{
			cout << "Delivering in same day is : Not Available " << endl << endl;
		}
	}

};


/// Base class : [Order]
class Order {
	string orderId; 
	string customerName; 
	double  totalPrice; 
	Delivery* delivery;
public:
	Order(){
		orderId = "Unknown";
		customerName = "Unknown";
		totalPrice = 0.0;
		delivery = nullptr;
	}
	Order(string orderId, string customerName, double  totalPrice, Delivery* delivery) {

		this->orderId = orderId;
		this->customerName = customerName;
		this->totalPrice = totalPrice;
		this->delivery = delivery;

	}
	void assignDelivery(Delivery* delivery) {
		this->delivery = delivery;
	}
	virtual void printOrderDetails() {
		cout << "## Order Details : " << endl <<endl;
		cout << "Order Id : " << orderId << endl;
		cout << "Customer Name : " << customerName << endl;
		cout << "Total Price : " << totalPrice << " $" << endl << endl;
		if (delivery!=nullptr)
		{
			delivery->showDeliveryInfo();
		}
		else
		{
			cout << "No delivery assigned" << endl;
		}
	}
	double getTotalPrice() {
		return totalPrice;
	}
};


/// Child class : [PrimeOrder]
class PrimeOrder :public Order {
	double discountRate;
public:
	PrimeOrder(string orderId, string customerName, double  totalPrice, Delivery* delivery, double discountRate) :Order(orderId, customerName, totalPrice, delivery) {
		this->discountRate = discountRate;
	}
	void printOrderDetails() override {
		Order::printOrderDetails();
		cout << "## Prime Order Details : " << endl <<endl;
		cout << "Discount Rate : " << discountRate << " %" << endl;
		cout << "Final price after Discount : " << getTotalPrice() - (getTotalPrice() * (discountRate / 100)) << " $" << endl;
		cout << "Note : you can know delivary details !" << endl;
	}

};








/// Checking this system --->>> :

int main()
{
	StandardDelivery mena("SD_2026_100", 25, 3);
	mena.showDeliveryInfo();
	cout << "The delivery costs : " << mena.calculateDeliveryCost(5) << " $" << endl<<endl;
	cout << "=================================" << endl << endl;


	ExpressDelivery mayer("ED_2026_101", 50, false);
	mayer.showDeliveryInfo();
	cout << "The delivery costs : " << mayer.calculateDeliveryCost(5) << " $" << endl<<endl;
	cout << "=================================" << endl << endl;


	ExpressDelivery wael("ED_2026_102", 60, true);
	wael.showDeliveryInfo();
	cout << "The delivery costs : " << wael.calculateDeliveryCost(5) << " $" << endl<<endl;
	cout << "=================================" << endl << endl;



	Order order_1("O_001", "Thomas", 1000,&mena);
	order_1.printOrderDetails();

	order_1.assignDelivery(&mayer);
	cout <<endl<< "# Order 1 after modifing the delivery :" << endl<<endl;
	order_1.printOrderDetails();
	cout << "=================================" << endl << endl;



	PrimeOrder order_2("PO_002", "Ali", 1500, &wael, 15);
	order_2.printOrderDetails();

	order_2.assignDelivery(&mayer);
	cout << endl << "# Order 2 after modifing the delivery :" << endl << endl;
	order_2.printOrderDetails();
	cout << "=================================" << endl << endl;



	Delivery* delivery_ptr1 = new StandardDelivery("SD_2026_103", 40, 4);
	Delivery* delivery_ptr2 = new ExpressDelivery("ED_2026_104", 30, true);

	delivery_ptr1->showDeliveryInfo();
	cout << "=================================" << endl << endl;

	delivery_ptr2->showDeliveryInfo();
	cout << "=================================" << endl << endl;

	delete delivery_ptr1;
	delete delivery_ptr2;

}

