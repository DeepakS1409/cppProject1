
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

class Item
{
protected:
    int id;
    string name;
    string location;
    string date;

public:
    void getDetails()
    {
        cout << "Enter Item ID: ";
        cin >> id;

        cin.ignore();

        cout << "Enter Item Name: ";
        getline(cin, name);

        cout << "Enter Location: ";
        getline(cin, location);

        cout << "Enter Date: ";
        getline(cin, date);
    }

    void display()
    {
        cout << "\nItem ID: " << id;
        cout << "\nItem Name: " << name;
        cout << "\nLocation: " << location;
        cout << "\nDate: " << date << endl;
    }

    int getId()
    {
        return id;
    }

    virtual string getType() = 0;
};

class LostItem : public Item
{
public:
    string getType()
    {
        return "LOST";
    }
};

class FoundItem : public Item
{
public:
    string getType()
    {
        return "FOUND";
    }
};

class LostAndFound
{
    vector<Item*> items;

public:

    void addItem()
    {
        int choice;

        cout << "\n1. Lost Item";
        cout << "\n2. Found Item";
        cout << "\nEnter Choice: ";
        cin >> choice;

        Item *temp;

        if (choice == 1)
            temp = new LostItem();
        else if (choice == 2)
            temp = new FoundItem();
        else
        {
            cout << "Invalid Choice!\n";
            return;
        }

        temp->getDetails();

        items.push_back(temp);

        cout << "\nItem Added Successfully!\n";

        saveToFile();
    }

    void displayItems()
    {
        if (items.empty())
        {
            cout << "\nNo Items Available!\n";
            return;
        }

        for (int i = 0; i < items.size(); i++)
        {
            cout << "\nType: " << items[i]->getType();
            items[i]->display();
        }
    }

    void searchItem()
    {
        int searchId;
        bool found = false;

        cout << "\nEnter Item ID to Search: ";
        cin >> searchId;

        for (int i = 0; i < items.size(); i++)
        {
            if (items[i]->getId() == searchId)
            {
                cout << "\nItem Found!";
                cout << "\nType: " << items[i]->getType();
                items[i]->display();
                found = true;
            }
        }

        if (!found)
            cout << "\nItem Not Found!\n";
    }

    void saveToFile()
    {
        ofstream file("items.txt");

        for (int i = 0; i < items.size(); i++)
        {
            file << items[i]->getType() << endl;
            file << items[i]->getId() << endl;
        }

        file.close();
    }

    ~LostAndFound()
    {
        for (int i = 0; i < items.size(); i++)
        {
            delete items[i];
        }
    }
};

int main()
{
    LostAndFound system;

    int choice;

    do
    {
        cout << "\n===== CAMPUS LOST AND FOUND SYSTEM =====";
        cout << "\n1. Add Lost/Found Item";
        cout << "\n2. Display All Items";
        cout << "\n3. Search Item";
        cout << "\n4. Exit";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                system.addItem();
                break;

            case 2:
                system.displayItems();
                break;

            case 3:
                system.searchItem();
                break;

            case 4:
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while (choice != 4);

    return 0;
}
