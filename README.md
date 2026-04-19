# Programming-Assignment-621
Multi-branch Banking Management System in C++

1) How to Compile and run the system
2) Default teller login credentials
3) How to create customer accounts and view generated PINs
4) How customers log in and perform transactions

1) HOW TO COMPILE AND RUN THE SYSTEM
 (needa figure this on eout soon)


2) DEFAULT TELLER LOGIN CREDENTIALS
   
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

        Test Customer account 1 (Savings):
        First Name: Marty
        Last Name McFly
        Account Number: Savings-B001-50003
         PIN: 50003


        Test Customer Account 2 (Cheque):
        First Name: Sherlock
        Last Name: Holmes
        Account Number: Cheque-B002-94610,
         PIN: 94610


        Test Customer Account 3 (Fixed Deposit):
        First Name: Userman
        Last Name : Testing
        Account Number: Fixed Deposit-B003-46433
         PIN: 46433
