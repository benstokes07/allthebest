// Assignment 2 - Problem 5
// WAP to simulate a faculty database as a hash table. Search a particular faculty
// with his ID number by using MOD as a hash function for linear probing method
// of collision handling technique. Assume suitable data for faculty record.
//
// Time Complexity:
//   - Insert / Search: O(1) average case, O(TABLE_SIZE) worst case (all slots collide)
//   - Display: O(TABLE_SIZE)
// Space Complexity: O(TABLE_SIZE) for the hash table array

#include <iostream>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

struct Faculty
{
    int id;
    string name;
    string department;
    bool occupied;
};

Faculty hashTable[TABLE_SIZE];

void initTable()
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        hashTable[i].id = -1;
        hashTable[i].name = "";
        hashTable[i].department = "";
        hashTable[i].occupied = false;
    }
}

int hashMod(int id)
{
    return id % TABLE_SIZE;
}

void insertFaculty(int id, string name, string dept)
{
    int index = hashMod(id);
    int start = index;

    while (hashTable[index].occupied)
    {
        index = (index + 1) % TABLE_SIZE;
        if (index == start)
        {
            cout << "Hash table is full! Cannot insert ID " << id << ".\n";
            return;
        }
    }

    hashTable[index].id = id;
    hashTable[index].name = name;
    hashTable[index].department = dept;
    hashTable[index].occupied = true;
    cout << "Inserted at index " << index << ".\n";
}

void searchFaculty(int id)
{
    int index = hashMod(id);
    int start = index;

    while (hashTable[index].occupied)
    {
        if (hashTable[index].id == id)
        {
            cout << "\nFaculty Found at index " << index << ":\n";
            cout << "ID: " << hashTable[index].id
                 << " | Name: " << hashTable[index].name
                 << " | Dept: " << hashTable[index].department << endl;
            return;
        }
        index = (index + 1) % TABLE_SIZE;
        if (index == start)
            break;
    }
    cout << "Faculty with ID " << id << " not found.\n";
}

void displayTable()
{
    cout << "\n--- Faculty Hash Table (MOD + Linear Probing) ---\n";
    cout << "Index\tID\tName\t\tDepartment\n";
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        cout << i << "\t";
        if (hashTable[i].occupied)
            cout << hashTable[i].id << "\t" << hashTable[i].name << "\t\t" << hashTable[i].department << endl;
        else
            cout << "EMPTY\n";
    }
}

int main()
{
    initTable();
    int choice, id;
    string name, dept;

    do
    {
        cout << "\n1. Insert Faculty\n2. Search Faculty\n3. Display Hash Table\n4. Exit\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter Faculty ID, Name, Department: ";
            cin >> id >> name >> dept;
            insertFaculty(id, name, dept);
            break;
        case 2:
            cout << "Enter Faculty ID to search: ";
            cin >> id;
            searchFaculty(id);
            break;
        case 3:
            displayTable();
            break;
        case 4:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 4);

    return 0;
}
