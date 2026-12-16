// WAP to simulate a faculty database as a hash table. 
// Search a particular faculty with his ID number by using MOD as a hash function
//  for linear probing method of collision handling technique.
//   Assume suitable data for faculty record.

#include <iostream>
using namespace std;

#define SIZE 10

struct Faculty
{
    int id;
    string name;
};

Faculty hashTable[SIZE];

// Insert faculty record
void insert(int id, string name)
{
    int index = id % SIZE;

    // Linear probing
    while (hashTable[index].id != -1)
    {
        index = (index + 1) % SIZE;
    }

    hashTable[index].id = id;
    hashTable[index].name = name;

    cout << "Faculty record inserted!\n";
}

// Search faculty using ID
void search(int id)
{
    int index = id % SIZE;
    int start = index;

    while (hashTable[index].id != -1)
    {
        if (hashTable[index].id == id)
        {
            cout << "\nFaculty Found!\n";
            cout << "Faculty ID: " << hashTable[index].id << endl;
            cout << "Faculty Name: " << hashTable[index].name << endl;
            return;
        }

        index = (index + 1) % SIZE;

        if (index == start)
            break;
    }

    cout << "Faculty not found!\n";
}

// Display hash table
void display()
{
    cout << "\nHash Table:\n";

    for (int i = 0; i < SIZE; i++)
    {
        cout << i << " : ";

        if (hashTable[i].id == -1)
            cout << "Empty";
        else
            cout << hashTable[i].id << " " << hashTable[i].name;

        cout << endl;
    }
}

int main()
{
    int choice, id;
    string name;

    // Initialize hash table
    for (int i = 0; i < SIZE; i++)
        hashTable[i].id = -1;

    // Insert sample faculty records
    insert(101, "Amit");
    insert(102, "Rahul");
    insert(111, "Priya");
    insert(105, "Sneha");

    do
    {
        cout << "\n===== FACULTY DATABASE =====";
        cout << "\n1. Insert Faculty";
        cout << "\n2. Search Faculty";
        cout << "\n3. Display Hash Table";
        cout << "\n4. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                cout << "Enter Faculty ID: ";
                cin >> id;
                cout << "Enter Faculty Name: ";
                cin >> name;
                insert(id, name);
                break;

            case 2:
                cout << "Enter Faculty ID to search: ";
                cin >> id;
                search(id);
                break;

            case 3:
                display();
                break;

            case 4:
                cout << "Thank you!\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 4);

    return 0;
}
