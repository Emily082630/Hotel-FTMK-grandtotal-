#include <iostream>
#include <iomanip>
using namespace std;

//function prototypes
float getPrice(int type);
float calculateDiscount(int night);
void computeAmounts(float price, int night, float dis, float& subtotal, float& discount, float& finaltotal);
float applyPromo(float subtotal, char promo, float& dis);
void displayMessage(float finaltotal);
void displaySummary(float price, int night, float subtotal, float discount, float finaltotal, float dis);



int main()
{
	int type, night;
	float price, subtotal, discount, finaltotal, dis, promoprice, grandtotal=0;
	char promo, booking;

	cout << "========================================\n";
	cout << "   FTMK GRAND HOTEL BOOKING SYSTEM\n";
	cout << "========================================\n";
	cout << "1. Standard Room - RM150.00 per night\n";
	cout << "2. Deluxe Room   - RM200.00 per night\n";
	cout << "3. Suite Room    - RM300.00 per night\n";
	cout << "----------------------------------------\n";

	do {
		cout << "Enter room type (1-3) : ";
		cin >> type;
		cout << "Enter room of nights  : ";
		cin >> night;

		switch (type) {
		case 1: cout << "\nYou selected Standard Room.\n";
			break;
		case 2: cout << "\nYou selected Deluxe Room.\n";
			break;
		case 3: cout << "\nYou selected Suite Room.\n";
			break;
		default: cout << "\nInvalid room type.\n";
		}//end swtich



		cout << "\nDo you have a promo code? (Y for Yes / N for No): ";
		cin >> promo;

		cout << fixed << setprecision(2);
		cout << "\n------------------ BOOKING SUMMARY ------------------\n";

		//calling a function - getPrice
		price = getPrice(type);

		cout << "Nights Stayed    : " << night << "\n";

		//calling a function - calculateDiscount
		dis = calculateDiscount(night);

		//calling a function - computeAmounts
		computeAmounts(price, night, dis, subtotal, discount, finaltotal);

		//calling a function - applyPromo
		float promoDiscount = applyPromo(subtotal, promo, dis);
		discount += promoDiscount;
		finaltotal -= promoDiscount;

		//display
		displaySummary(price, night, subtotal, discount, finaltotal, dis);

		//calling a function - displayMessage
		displayMessage(finaltotal);

		// add to grand total
		grandtotal += finaltotal;

		cout << "\n----------------------------------------------------\n";
		//Add more room booking
		cout << "\nMake more booking? (Y/N) :";
		cin >> booking;
		cout << "\n----------------------------------------------------\n";
	} while (booking == 'Y' || booking == 'y');

	cout << "GRAND TOTAL FOR ALL BOOKINGS\n";
	cout << fixed << setprecision(2);
	cout << "Grand Total: RM" << grandtotal << "\n";

}



//funtion declaration - getPrice
float getPrice(int type) {
	float price;
	switch (type) {
	case 1: price = 150.00;
		break;
	case 2: price = 200.00;
		break;
	case 3: price = 300.00;
		break;
	}//end switch
	cout << "Price per Night  : RM" << price << "\n";
	return price;
}


//function declaration - calculateDiscount
float calculateDiscount(int night) {
	float dis;
	if (night > 5) {
		dis = 0.1;
	}
	else if (night > 3) {
		dis = 0.05;
	}
	else {
		dis = 0;
	}
	return dis;
}


//function declaration - computeAmounts
void computeAmounts(float price, int night, float dis, float& subtotal, float& discount, float& finaltotal) {
	subtotal = price * night;
	discount = subtotal * dis;
	finaltotal = subtotal - discount;
}


//function declaration - applyPromo
float applyPromo(float subtotal, char promo, float& dis) {
	float promoDiscount = 0;
	if (promo == 'Y' || promo == 'y') {
	dis += 0.1;
		promoDiscount = subtotal * 0.1; //10% extra discount
	}
	return promoDiscount;
}


//function declaration - displayMessage
void displayMessage(float finaltotal) {
	if (finaltotal >= 1200) {
		cout << "VIP CUSTOMER: You are eligible for free airport transfer.";
	}
	else if (finaltotal < 300) {
		cout << "VIP CUSTOMER: Enjoy your vacation.";
	}
	else {
		cout << "VIP CUSTOMER: Thank you for booking with FTMK Grand Hotel.";
	}
}

//function declaration - displaySummary
void displaySummary(float price, int night, float subtotal, float discount, float finaltotal, float dis) {
	//cout << "\n------------------ BOOKING SUMMARY ------------------\n";
	cout << fixed << setprecision(2);

	//cout << "Price per Night  : RM" << price << "\n";
	//cout << "Nights Stayed    : " << night << "\n";

	cout << "Subtotal         : RM" << subtotal << "\n";

	cout << "Discount (" << (dis * 100) << "%) : RM" << discount << "\n";

	cout << "----------------------------------------------------\n";
	cout << "Final Total      : RM" << finaltotal << "\n";
	cout << "----------------------------------------------------\n";
}