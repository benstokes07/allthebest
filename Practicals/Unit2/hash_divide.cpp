// WAP to simulate a faculty database as a hash table.
// Search a particular faculty with his ID number by using 'divide' as a hash function 
// for linear probing with chaining without replacement method of collision handling technique. 
// Assume suitable data for faculty record.


#include <iostream> 
using namespace std;

#define SIZE 10

struct Faculty
{
    int id;
    string name;
};

Faculty HT[SIZE];

// Insert faculty record
void insert(int id, string name)
{
    int index = id % SIZE;

    if (HT[index].id == -1)
    {
        HT[index].id = id;
        HT[index].name = name;
        return;
    }

    // Linear probing
    int i = (index + 1) % SIZE;

    while (i != index && HT[i].id != -1)
        i = (i + 1) % SIZE;

    if (i == index)
    {
        cout << "Hash Table Full!\n";
        return;
    }

    HT[i].id = id;
    HT[i].name = name;

    // Chain using the next available position
    int j = index;

    while (HT[j].id % SIZE != index ||
           (j != index && HT[j].id % SIZE == index))
    {
        if ((j + 1) % SIZE == i)
            break;

        j = (j + 1) % SIZE;
    }
}

// Search faculty
void search(int id)
{
    int index = id % SIZE;
    int i = index;

    do
    {
        if (HT[i].id == id)
        {
            cout << "\nFaculty Found!";
            cout << "\nID: " << HT[i].id;
            cout << "\nName: " << HT[i].name << endl;
            return;
        }

        i = (i + 1) % SIZE;

    } while (i != index && HT[i].id != -1);

    cout << "Faculty Not Found!\n";
}

int main()
{
    int id, choice;
    string name;

    for (int i = 0; i < SIZE; i++)
        HT[i].id = -1;

    // Sample records
    HT[1] = {101, "Amit"};
    HT[2] = {102, "Rahul"};
    HT[3] = {111, "Priya"};

    do
    {
        cout << "\n1. Insert Faculty";
        cout << "\n2. Search Faculty";
        cout << "\n3. Display Hash Table";
        cout << "\n4. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            cout << "Enter ID and Name: ";
            cin >> id >> name;
            insert(id, name);
        }
        else if (choice == 2)
        {
            cout << "Enter Faculty ID: ";
            cin >> id;
            search(id);
        }
        else if (choice == 3)
        {
            for (int i = 0; i < SIZE; i++)
            {
                cout << i << " : ";
                if (HT[i].id == -1)
                    cout << "Empty";
                else
                    cout << HT[i].id << " " << HT[i].name;
                cout << endl;
            }
        }

    } while (choice != 4);

    return 0;
}
