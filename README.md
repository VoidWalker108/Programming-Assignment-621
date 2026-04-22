# Programming-Assignment-621


Multi-branch Banking Management System in C++
Student Number: 402500231

1) How to Compile and run the system
2) Default teller login credentials
3) How to create customer accounts and view generated PINs
4) How customers log in and perform transactions

1) HOW TO COMPILE AND RUN THE SYSTEM
    
    Open the build folder and run main.exe
    The program will open in the terminal.


2) DEFAULT TELLER LOGIN CREDENTIALS (Username, Password)
   
    Teller 1
    ID: T001
    Username: John Smith
    Password: pass123
    Branch: B001

    Teller 2
    ID: T002
    Username: James Bond
    Password: Agent007
    Branch: B002

    Teller 3
    ID: admin
    Username: Jane Doe
    Password: admin
    Branch: B003

    *Note
    There is a hidden option on the Welcome/Login screen which allows for Teller Creation.
    I have kept it in the final iteration of the assignment for testing purposes.
    To access the hidden Teller Creation option, select "0" when prompted to select between Customer login or Teller login.
    The program will terminate after creating a new Teller Login. To create another one, the program must run again and choice "0" selected again. (It is a feature intended only for testing and can be easily removed by deleting the option to select '0').
    


3) Customer Creation and PIN viewing.

    Once Logged in as a teller, select option 1 to create a new customer account.
    It will prompt you to fill in information and store it in the customer.dat file.

    Once created, it will present the teller with the customer's account number and pin.

    NOTE: the last 5 digits of the account number is also the pin. This makes it easy for testing purposes.
    Changing the Pin works and is recommended for any new account creations.

    Customer Pins can be viewed under "View Customer Details"
    It requires the account number of the customer, and will provide the logged in teller with the requested information.


4) Customer login and processes.

    On the welcome page, select option 2 (Customer).
    It will prompt the user for an account number.

   ** NOTE, CUSTOMERS MUST BE CREATED IN ORDER TO LOG IN.
   REFER TO " 3) CUSTOMER CREATION AND PIN VIEWING", ELSE IT WILL STATE 'NO ENTRY FOUND, FILE HAS NO CUSTOMERS.'

   Enter the account number.
   It will then ask for a PIN.

   Default pin is last 5 digits of account number.

   Once logged in, customer can:
   View Balance
   Perform Transactions
   View Statements
   Change PIN (Highly recommended for first time users)