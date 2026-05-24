/*
    Author: Oche Tony Ali
    Purpose: Lab01 Program!
    Date: Febuary 16 2026
*/
#include <iostream>
//I could use cmath if I do not want to do radius*radius
using namespace std;

//Macros and Constants
#define pi 3.14

int main(){
float radius = 2; //in feet
float depth = 0.33; //in feet
float pool = radius*radius*depth*pi*7.5; //feet*feet*feet * (gallon/feet^3) = gallon
cout << "The volume of kiddie pool with the radius of " << radius << "ft and a depth of " << depth << "ft is " << pool << " gallons." << endl; //prints volume
float wgtgallon = 8.34; //gallon
float amgallon = 5; //unitless; an amount
cout <<"The weight of 5 gallons of water is " << wgtgallon*amgallon << " lbs." << endl; //prints 5gal weight
cout <<"The total weight of water you moved this summer is " <<wgtgallon*amgallon*8*16 << " lbs." <<endl; //prints summer weight
cout << "Please tell me the amount of tea (in 8 ounce cups) you have drunk today" <<endl; //prompts user to put in cups of tea
float drink = 0; //in cups
cin >> drink;
cout << "Wow. " << drink*47 <<" mg of caffein through tea. That's a lot." <<endl; //tells user about caffeine result (mg)
}
