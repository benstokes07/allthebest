// Assignment 2 - Problem 6
// WAP to simulate a faculty database as a hash table. Search a particular faculty
// with his ID number by using 'divide' as a hash function for linear probing with
// chaining without replacement method of collision handling technique.
// Assume suitable data for faculty record.
//
// Time Complexity:
//   - Insert / Search: O(1) average case, O(TABLE_SIZE) worst case
//   - Display: O(TABLE_SIZE)
// Space Complexity: O(TABLE_SIZE) for the hash table array with chain links

#include <iostream>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

struct Faculty
{
    int id;
    string name;
    string department;
    int chain;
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
        hashTable[i].chain = -1;
        hashTable[i].occupied = false;
    }
}

// Divide hash function (using integer division / modulo mapping to table size)
int hashDivide(int id)
{
    return (id / 10) % TABLE_SIZE;
}

void insertFaculty(int id, string name, string dept)
{
    int home = hashDivide(id);

    if (!hashTable[home].occupied)
    {
        hashTable[home] = {id, name, dept, -1, true};
        cout << "Inserted at home index " << home << ".\n";
        return;
    }

    // Find next free slot using linear probing
    int freeIdx = (home + 1) % TABLE_SIZE;
    while (freeIdx != home && hashTable[freeIdx].occupied)
    {
        freeIdx = (freeIdx + 1) % TABLE_SIZE;
    }

    if (freeIdx == home)
    {
        cout << "Hash table is full!\n";
        return;
    }

    hashTable[freeIdx] = {id, name, dept, -1, true};

    // Chaining without replacement: link to end of chain for same home bucket
    int curr = home;
    if (hashDivide(hashTable[home].id) == home)
    {
        while (hashTable[curr].chain != -1)
        {
            curr = hashTable[curr].chain;
        }
        hashTable[curr].chain = freeIdx;
    }
    else
    {
        // Find any existing element with the same home address to chain from
        for (int i = 0; i < TABLE_SIZE; i++)
        {
            if (i != freeIdx && hashTable[i].occupied && hashDivide(hashTable[i].id) == home)
            {
                curr = i;
                while (hashTable[curr].chain != -1)
                    curr = hashTable[curr].chain;
                hashTable[curr].chain = freeIdx;
                break;
            }
        }
    }

    cout << "Collision resolved! Inserted at index " << freeIdx << " (home = " << home << ").\n";
}

void searchFaculty(int id)
{
    int home = hashDivide(id);
    int curr = home;

    // Follow chain if home belongs to same hash bucket
    if (hashTable[curr].occupied && hashDivide(hashTable[curr].id) == home)
    {
        while (curr != -1)
        {
            if (hashTable[curr].id == id)
            {
                cout << "\nFaculty Found at index " << curr << ":\n";
                cout << "ID: " << hashTable[curr].id
                     << " | Name: " << hashTable[curr].name
                     << " | Dept: " << hashTable[curr].department << endl;
                return;
            }
            curr = hashTable[curr].chain;
        }
    }
    else
    {
        // Linear scan fallback if home was occupied by a different hash bucket
        for (int i = 0; i < TABLE_SIZE; i++)
        {
            if (hashTable[i].occupied && hashTable[i].id == id)
            {
                cout << "\nFaculty Found at index " << i << ":\n";
                cout << "ID: " << hashTable[i].id
                     << " | Name: " << hashTable[i].name
                     << " | Dept: " << hashTable[i].department << endl;
                return;
            }
        }
    }

    cout << "Faculty with ID " << id << " not found.\n";
}

void displayTable()
{
    cout << "\n--- Faculty Hash Table (Divide + Chaining Without Replacement) ---\n";
    cout << "Index\tID\tName\t\tDept\tChain\n";
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        cout << i << "\t";
        if (hashTable[i].occupied)
        {
            cout << hashTable[i].id << "\t"
                 << hashTable[i].name << "\t\t"
                 << hashTable[i].department << "\t"
                 << hashTable[i].chain << endl;
        }
        else
        {
            cout << "EMPTY\t-\t\t-\t-1\n";
        }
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
