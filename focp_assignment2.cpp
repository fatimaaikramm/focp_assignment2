#include <iostream>
#include <string>
using namespace std;

const int MAX = 10;
// TASK 1: SEAL FUNCTION

unsigned int generateSeal(string text, unsigned int seed)
{
    unsigned long long hash = seed;

    // Visit every character of the text
    for (int i = 0; i < text.length(); i++)
    {
        // Get ASCII value of the character
        int character = text[i];

        // Calculate the seal using arithmetic and XOR
        hash = (hash * 31 + character) ^ seed;

        // Keep the number within a fixed range
        hash = hash % 1000000007;
    }
    return (unsigned int)hash;
}
// TASK 2: ADD ENTRY FUNCTION
void addEntry(string dates[], string texts[],
    unsigned int seals[], unsigned int prevSeals[],
    int& count, unsigned int seed)
{
    // Check if diary is full
    if (count == MAX)
    {
        cout << "\nDiary is full!\n";
        return;
    }

    cout << "\nEnter date: ";
    getline(cin, dates[count]);

    cout << "Enter diary text: ";
    getline(cin, texts[count]);

    // First entry has previous seal = 0
    if (count == 0)
    {
        prevSeals[count] = 0;
    }
    else
    {
        // Store the seal of the previous entry
        prevSeals[count] = seals[count - 1];
    }

    // Combine date, text and previous seal
    string combined = dates[count] + texts[count]
        + to_string(prevSeals[count]);

    // Generate seal
    seals[count] = generateSeal(combined, seed);

    // Increase entry count
    count++;

    cout << "\nEntry added successfully!\n";
}
// TASK 2: DISPLAY ALL ENTRIES
void displayAll(string dates[], string texts[],
    unsigned int seals[], unsigned int prevSeals[],
    int count)
{
    if (count == 0)
    {
        cout << "\nDiary is empty!\n";
        return;
    }

    for (int i = 0; i < count; i++)
    {
        cout << "\nEntry Number: " << i + 1 << endl;
        cout << "Date: " << dates[i] << endl;
        cout << "Text: " << texts[i] << endl;
        cout << "Previous Seal: " << prevSeals[i] << endl;
        cout << "Seal: " << seals[i] << endl;

        cout << "--------------------------\n";
    }
}
// TASK 3: VERIFY DIARY FUNCTION
bool verifyDiary(string dates[], string texts[],
    unsigned int seals[], unsigned int prevSeals[],
    int count, unsigned int seed)
{
    // Check every entry
    for (int i = 0; i < count; i++)
    {
        // Check previous seal connection
        if (i == 0)
        {
            if (prevSeals[i] != 0)
            {
                cout << "\nEntry 1 failed!\n";
                cout << "Reason: Previous seal is not zero.\n";
                return false;
            }
        }
        else
        {
            if (prevSeals[i] != seals[i - 1])
            {
                cout << "\nEntry " << i + 1 << " failed!\n";
                cout << "Reason: Previous seal does not match.\n";
                return false;
            }
        }
        // Recalculate the seal
        string combined = dates[i] + texts[i]
            + to_string(prevSeals[i]);
        unsigned int newSeal = generateSeal(combined, seed);
        // Compare calculated seal with stored seal
        if (newSeal != seals[i])
        {
            cout << "\nEntry " << i + 1 << " failed!\n";
            cout << "Reason: Seal does not match.\n";
            return false;
        }
    }
    cout << "\nDiary verification successful!\n";
    cout << "All entries are valid.\n";

    return true;
}
// MAIN FUNCTION
int main()
{
    // Arrays to store diary information
    string dates[MAX];
    string texts[MAX];

    unsigned int seals[MAX];
    unsigned int prevSeals[MAX];

    int count = 0;
    unsigned int seed;

    cout << "========== SEALED DIARY ==========\n";

    cout << "Enter group seed: ";
    cin >> seed;

    cin.ignore();
    // TASK 1: TEST SEAL FUNCTION
    cout << "\n========== TASK 1 ==========\n";
    cout << "Hello: " << generateSeal("Hello", seed) << endl;
    cout << "Hellp: " << generateSeal("Hellp", seed) << endl;
    cout << "hello: " << generateSeal("hello", seed) << endl;
    int choice;
    // MAIN MENU
    do
    {
        cout << "\n========== MAIN MENU ==========\n";
        cout << "1. Add Entry\n";
        cout << "2. Display Entries\n";
        cout << "3. Verify Diary\n";
        cout << "4. Tamper Entry\n";
        cout << "5. Exit\n";

        cout << "\nEnter choice: ";
        cin >> choice;

        cin.ignore();

        switch (choice)
        {
            // ADD ENTRY
        case 1:
            addEntry(dates, texts, seals, prevSeals,
                count, seed);
            break;
            // DISPLAY ENTRIES
        case 2:
            displayAll(dates, texts, seals,
                prevSeals, count);
            break;
            // VERIFY DIARY
        case 3:
            verifyDiary(dates, texts, seals,
                prevSeals, count, seed);
            break;
            // TAMPER ENTRY
        case 4:
        {
            if (count == 0)
            {
                cout << "\nDiary is empty!\n";
                break;
            }
            int entryNumber;

            cout << "\nEnter entry number to tamper: ";
            cin >> entryNumber;
            cin.ignore();

            // Check whether entry number is valid
            if (entryNumber < 1 || entryNumber > count)
            {
                cout << "\nInvalid entry number!\n";
                break;
            }

            int index = entryNumber - 1;

            cout << "Enter new text: ";
            getline(cin, texts[index]);

            int option;

            cout << "\n1. Change text only\n";
            cout << "2. Change text and reseal this entry\n";
            cout << "Enter choice: ";
            cin >> option;
            cin.ignore();

            if (option == 2)
            {
                // Generate a new seal for this entry only
                string combined = dates[index] + texts[index]
                    + to_string(prevSeals[index]);

                seals[index] = generateSeal(combined, seed);

                cout << "\nEntry resealed successfully!\n";
            }
            else if (option == 1)
            {
                cout << "\nText changed without updating seal.\n";
            }
            else
            {
                cout << "\nInvalid choice!\n";
            }

            // Update the next entry's previous seal if required
            if (option == 2 && index < count - 1)
            {
                int update;

                cout << "\nUpdate next entry's previous seal?\n";
                cout << "1. Yes\n";
                cout << "2. No\n";
                cout << "Enter choice: ";
                cin >> update;
                cin.ignore();

                if (update == 1)
                {
                    prevSeals[index + 1] = seals[index];

                    cout << "\nNext previous seal updated!\n";
                }
            }

            break;
        }
        // EXIT
        case 5:
            cout << "\nExiting program...\n";
            break;

        default:
            cout << "\nInvalid menu choice!\n";
        }

    } while (choice != 5);

    return 0;
}