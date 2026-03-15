#include <iostream>
#include <cstdlib> //srand()
#include <ctime> //time()

using namespace std;

#define RED "\033[31m"
#define BLUE "\033[34m"
#define RESET "\033[0m"
#define ORANGE "\033[38;5;208m"


void computerMove(char board[])
{
    int pos;

    do
    {
        pos = rand() % 9;
    } while (board[pos] == 'X' || board[pos] == 'O');
    
    board[pos] = 'O';
}

void printCell(char c)
{
    if (c == 'X')
        cout << RED << c << RESET;
    else if (c == 'O')
        cout << BLUE << c << RESET;
    else
        cout << c;
}

// void showBoard(char board[])
// {
//     cout << "\n\t     |" << "   " << "  |" << "     " << endl;
//     cout << "\t  ";
//     printCell(board[0]);
//     cout << "  |" << "  ";
//     printCell(board[1]);
//     cout << "  |" << "  ";
//     printCell(board[2]);
//     cout << endl;
//     cout << "\t_____|" << "___" << "__|" << "_____" << endl;

//     cout << "\t     |" << "   " << "  |" << "     " << endl;
//     cout << "\t  ";
//     printCell(board[3]);
//     cout << "  |" << "  ";
//     printCell(board[4]);
//     cout << "  |" << "  ";
//     printCell(board[5]);
//     cout << endl;
//     cout << "\t_____|" << "___" << "__|" << "_____" << endl;

//     cout << "\t     |" << "   " << "  |" << "     " << endl;
//     cout << "\t  ";
//     printCell(board[6]);
//     cout << "  |" << "  ";
//     printCell(board[7]);
//     cout << "  |" << "  ";
//     printCell(board[8]);
//     cout << endl;
//     cout << "\t     |" << "   " << "  |" << "     " << "\n"
//          << endl;
// }


//same board with better logic
void showBoard(char board[])
{
    cout << endl;

        cout << "\n\t     |" << "   " << "  |" << "     " << endl;

    for(int i = 0; i < 9; i++)
    {
        if(i % 3 == 0)
            cout << "\t  ";

        printCell(board[i]);

        if(i % 3 != 2)
            cout << "  |  ";
        else if(i != 8)
            cout << "\n\t_____|_____|_____\n\t     |     |     \n";
    }

        cout << "\n\t     |" << "   " << "  |" << "     " << endl;

    cout << endl << endl;
}



void resetBoard(char board[])
{
    for (int i = 0; i < 9; i++)
        board[i] = '1' + i;
}

void checkWin(char board[9], bool &end, int noOfPlayer)
{

    int win[8][3] = {{0, 1, 2}, {3, 4, 5}, {6, 7, 8}, {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, {0, 4, 8}, {2, 4, 6}};

    for (int i = 0; i < 8; i++)
    {

        int a = win[i][0];
        int b = win[i][1];
        int c = win[i][2];

        if (board[a] == board[b] && board[b] == board[c])
        {
            showBoard(board);
            if (board[a] == 'X')
            {
                if (noOfPlayer == 1)
                    cout << RED << "You (X) won" << RESET<<endl;
                    else
                    cout << RED << "Player 1 (X) wins" << RESET<<endl;
                end = true;
                return;
            }
            else if (board[a] == 'O')
            {
                // showBoard(board);
                if (noOfPlayer == 1)
                    cout << BLUE << "computer (O) wins" << RESET<<endl;
                else
                    cout << BLUE << "Player 2 (O) wins" << RESET<<endl;
                end = true;
                return;
            }
        }
    }

    int count = 0;
    for (int i = 0; i < 9; i++)
    {
        if (board[i] == 'X' || board[i] == 'O')
            count++;
    }

    if (count == 9)
    {

        showBoard(board);
        char isContinue;
        cout << ORANGE << "Game Draw" << RESET << endl;
        cout << "want to continue ? \npress Y to continue : ";
        cin >> isContinue;
        
        if (isContinue == 'y' || isContinue == 'Y')
        {
            resetBoard(board);
        }
        else
        {
            end = true;
        }
    }
}

int main()
{
    srand(time(0));

    bool end = false;

    char board[9] = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};
    int player = 1;
    int pos;
    int noOfPlayer;

    cout << "for playing with computer type 1 and with friend type 2" << endl;
    cin >> noOfPlayer;
    
    while (!end)
    {

        showBoard(board);
        if (noOfPlayer == 1)
        {
            if (player == 1)
            {
                cout << "Enter the position for Player : " << player << endl;
                // cin >> pos;

                if (!(cin >> pos))
                {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid input! Enter a number from 1-9.\n";
                    continue;
                }

                pos = pos - 1;

                if (pos < 0 || pos >= 9 || board[pos] == 'X' || board[pos] == 'O')
                {
                    cout << "position not exist \n enter the valid postion : \n";
                    continue;
                }

                board[pos] = 'X';
                player = 2;
            }
            else
            {
                computerMove(board);
                player = 1;
            }
        }

        else if (noOfPlayer == 2)
        {
            
            // showBoard(board);
            cout << "Enter the position for Player : " << player << endl;
            // cin >> pos;

            if (!(cin >> pos))
            {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input! Enter a number from 1-9.\n";
                continue;
            }
            
            pos = pos - 1;

            if (pos < 0 || pos >= 9 || board[pos] == 'X' || board[pos] == 'O')
            {
                cout << "position not exist \n enter the valid postion : \n";
                continue;
            }

            if (player == 1)
            {
                board[pos] = 'X';
                player = 2;
            }
            else
            {
                board[pos] = 'O';
                player = 1;
            }
        }
        else
        {
            cout << "Enter valid number 1 for computer 2 for friend";
            continue;
        }

        checkWin(board, end, noOfPlayer);
    }
}