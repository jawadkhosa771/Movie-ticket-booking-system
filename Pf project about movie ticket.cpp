#include <iostream>
#include <string>
#include <fstream>
using namespace std;

// CONSTANTS
const int TOTAL_MOVIES = 3;
const int TOTAL_SEATS = 15;

// GLOBAL ARRAYS
string movieNames[TOTAL_MOVIES] = {"Avengers", "Spider-Man", "IP Man"};
int seatBooked[TOTAL_MOVIES][TOTAL_SEATS];     // 0 = free , 1 = booked
string seatNames[TOTAL_MOVIES][TOTAL_SEATS];   // customer name
int seatPrice[TOTAL_MOVIES][TOTAL_SEATS];      // price for each seat
int totalEarnings[TOTAL_MOVIES];               // earnings for each movie

// ----------------------------------------------------
// FUNCTION: Load Data From File
// ----------------------------------------------------
void loadDataFromFile()
{
    ifstream fin("movie_data.txt");

    if (!fin)
    {
        cout << "No previous booking data found. Starting fresh...\n";
        return; // file does not exist, start new
    }

    int m, s, booked, price, earning;
    string name;

    while (fin >> m >> s >> booked >> name >> price >> earning)
    {
        seatBooked[m][s] = booked;
        seatNames[m][s] = (name == "none" ? "" : name);
        seatPrice[m][s] = price;
        totalEarnings[m] = earning;
    }

    fin.close();
}

// ----------------------------------------------------
// FUNCTION: Save Data To File
// ----------------------------------------------------
void saveDataToFile()
{
    ofstream fout("movie_data.txt");

    for (int m = 0; m < TOTAL_MOVIES; m++)
    {
        for (int s = 0; s < TOTAL_SEATS; s++)
        {
            fout << m << " " << s << " "
                 << seatBooked[m][s] << " "
                 << (seatNames[m][s] == "" ? "none" : seatNames[m][s]) << " "
                 << seatPrice[m][s] << " "
                 << totalEarnings[m] << endl;
        }
    }

    fout.close();
}

// ----------------------------------------------------
// FUNCTION: Display Movies
// ----------------------------------------------------
void displayMovies()
{
    cout << "\nAvailable Movies:\n";
    for (int i = 0; i < TOTAL_MOVIES; i++)
    {
        cout << i + 1 << ". " << movieNames[i] << endl;
    }
}

// ----------------------------------------------------
// FUNCTION: Display Seats
// ----------------------------------------------------
void displaySeats(int movie)
{
    cout << "\nSeats for " << movieNames[movie] << ":\n";
    for (int i = 0; i < TOTAL_SEATS; i++)
    {
        cout << "Seat " << i + 1 << ": "
             << (seatBooked[movie][i] ? "BOOKED (" + seatNames[movie][i] + ")" : "Available")
             << endl;
    }
}

// ----------------------------------------------------
// FUNCTION: Book Seat
// ----------------------------------------------------
void bookSeat()
{
    displayMovies();

    int movie, seat;
    cout << "\nEnter movie number: ";
    cin >> movie;
    movie--;

    displaySeats(movie);

    cout << "\nEnter seat number to book: ";
    cin >> seat;
    seat--;

    if (seatBooked[movie][seat] == 1)
    {
        cout << "Seat already booked!\n";
        return;
    }

    cout << "Enter your name: ";
    cin >> seatNames[movie][seat];

    cout << "Enter seat price: ";
    cin >> seatPrice[movie][seat];

    seatBooked[movie][seat] = 1;
    totalEarnings[movie] += seatPrice[movie][seat];

    cout << "Seat booked successfully!\n";

    saveDataToFile();
}

// ----------------------------------------------------
// FUNCTION: Cancel Seat
// ----------------------------------------------------
void cancelSeat()
{
    displayMovies();

    int movie, seat;
    cout << "\nEnter movie number: ";
    cin >> movie;
    movie--;

    displaySeats(movie);

    cout << "\nEnter seat number to cancel: ";
    cin >> seat;
    seat--;

    if (seatBooked[movie][seat] == 0)
    {
        cout << "Seat is not booked.\n";
        return;
    }

    totalEarnings[movie] -= seatPrice[movie][seat];

    seatBooked[movie][seat] = 0;
    seatNames[movie][seat] = "";
    seatPrice[movie][seat] = 0;

    cout << "Booking cancelled successfully!\n";

    saveDataToFile();
}

// ----------------------------------------------------
// FUNCTION: View Earnings
// ----------------------------------------------------
void viewEarnings()
{
    cout << "\nTotal Earnings:\n";
    for (int i = 0; i < TOTAL_MOVIES; i++)
    {
        cout << movieNames[i] << ": Rs. " << totalEarnings[i] << endl;
    }
}

// ----------------------------------------------------
// MAIN FUNCTION
// ----------------------------------------------------
int main()
{
    // Load previous saved data
    loadDataFromFile();

    int choice;

    while (true)
    {
        cout << "\n\n===== Movie Ticket Booking System =====\n";
        cout << "1. Book a Seat\n";
        cout << "2. Cancel Booking\n";
        cout << "3. View Seats\n";
        cout << "4. View Earnings\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1)
            bookSeat();
        else if (choice == 2)
            cancelSeat();
        else if (choice == 3)
        {
            int m;
            displayMovies();
            cout << "\nEnter movie number: ";
            cin >> m;
            m--;
            displaySeats(m);
        }
        else if (choice == 4)
            viewEarnings();
        else if (choice == 5)
        {
            saveDataToFile();
            cout << "Exiting... Data saved.\n";
            break;
        }
        else
            cout << "Invalid choice!\n";
    }

    return 0;
}
