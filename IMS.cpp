#include<iostream>
#include<iomanip>
#include<string>
#include<fstream> //For file operation.
using namespace std;
const int Maximum_Products=50;
struct Product
{
	string name;
	double price;
	int quantity;
};
Product Inventory[Maximum_Products];
int Number_of_Products=0; 
void SaveInventorytoafile() //Function to save inventory.

{
	ofstream outfile("inventory.txt"); //open a text file outside the program for writing.
	if(outfile.is_open())//check output file is successfully opened.
	{
		for(int a=0;a<Number_of_Products;a++)
		{
		outfile<<Inventory[a].name<<","<<Inventory[a].price<<","<<Inventory[a].quantity<<"\n";
		}
		outfile.close();
		cout<<"Inventory saved to file successfully.\n";
	}
	else
	{
		cout<<"Unable to open file."<<endl;
	}
}
void LoadInventoryfromfile()
{
	ifstream infile("inventory.txt");
	if(infile.is_open())
	{
		Number_of_Products=0;
		while(getline(infile,Inventory[Number_of_Products].name,','))
		{
			infile>>Inventory[Number_of_Products].price;
			infile.ignore();
			infile>>Inventory[Number_of_Products].quantity;
			infile.ignore();
			Number_of_Products++;
			if(Number_of_Products>=Maximum_Products)
			{
				cout<<"Alert:Maximum Number of Products Reached:\n";
				break;
			}
		}
		infile.close();
		cout<<"Inventory loaded from file successfully.\n";	
	}
	else
	{
cout<<"No old inventory file found.Starting with empty inventory.\n";
	}
}
void AddProduct()
{
	if(Number_of_Products<Maximum_Products)
	{
		Product Newproduct;
		cout<<"Enter Product name:";
		cin.ignore();
		getline(cin,Newproduct.name);
		cout<<"Enter Product price:Rs.";
		cin>>Newproduct.price;
		cout<<"Enter Initial quantity:";
		cin>>Newproduct.quantity;
		Inventory[Number_of_Products++]=Newproduct;
		cout<<"Product added successfully!\n";
	}
	else
	{
	cout<<"Inventory is full.You cannot add more Products.\n";
	}
}
void DisplayInventory()
{
	if(Number_of_Products==0)
	{
		cout<<"Inventory is Empty.\n";
	}
	else
	{
		cout<<"Inventory Contents:\n"<<setw(15)<<"Product Name"<<setw(10)<<"Price"<<setw(10)<<"Quantity"<<endl;
		for(int b=0;b<Number_of_Products;b++)
		{
			cout<<setw(15)<<Inventory[b].name<<setw(10)<<Inventory[b].price<<setw(10)<<Inventory[b].quantity<<endl;
		}
	}
}
int main()
{
	cout<<"----------------------------\n\tWelcome To\n____________________________  "<<endl;
cout<<"Inventory Management System\n----------------------------"<<endl;
	LoadInventoryfromfile();
	int choice;
	do
	{
	cout<<"\nInventory Managment System Menu List:\n";
		cout<<"1.Add Product\n2.Display Inventory\n3.Save Inventory to File\n0.Exit from the System\nEnter your Choice";
		cin>>choice;
		switch(choice)
		{
			case 1:
				AddProduct();
				break;
			case 2:
				DisplayInventory();
				break;
			case 3:
				SaveInventorytoafile();
				break;
			case 0:
		cout<<"Saving Inventory and Exiting.GoodBye!\n";
			SaveInventorytoafile();
			break;
			default:
				cout<<"Invalid Choice.Please try again.\n";
				}
		}
		while(choice!=0);
return 0;
}
