#include <stdio.h>
#include <string.h>

void budget_Bees(void);
void bees_Func(void);
float expense(int transact_count, float *p);

typedef struct{
        char phone_Number[11];
        char password[7];
        char username[50];
    } User;

    int choice = 0, category_choice = 0, transact_count = 0;
    float budget =0, withdraw=0, amount=0, savings=0, spent =0;
    char ch; 
    float transact_money[100];
    char category[5][100]= {"Food", "Travel", "Entertainment", "Shopping", "Others"};
    float *ptr = transact_money;
    char transact_cat[100][100];

int main(){
    User users[5] = {   {"1234567890", "abc123", "Ram"},
                        {"1122334455", "def456", "Shyam"},
                        {"9876543210", "ghi789", "Sita"},
                        {"6677889900", "jkl012", "Geeta"},
                        {"1357924680", "mno345", "Rahul"}
                       };
    
char enteredNumber[11];
char enteredPass[7], enteredName[50];
int i;
printf("**************************** WELCOME TO BUDGET BEES🐝 ******************************\n\n");
printf("~~~~~~~~~~~~~~~~~~~~~~~~ ¥OÜR PÉRSOÑĀŁ FIÑĀÑÇË ÇOMPĀÑIOÑ ~~~~~~~~~~~~~~~~~~~~~~~~~~~\n\n");
Signup:
printf("•Login or signup\n");
printf("Enter your phone number: ");
scanf("%s", &enteredNumber);
for(i = 0; i < 5; i++)
{
    if(strcmp(enteredNumber, users[i].phone_Number) == 0)
    {
        printf("Enter your 6 - digit password: ");
        scanf("%6s", enteredPass);

        if(strcmp(enteredPass, users[i].password) == 0)
        {
            printf("Login Successful!\n");
            printf("Welcome %s\n", users[i].username);

            bees_Func();
        }
        else
        {
            printf("Incorrect Password!\n");
            goto Signup;
        }

        break;
    }
}
if(i == 5)
{
    printf("No account exists with this phone number.\n");
    printf("Let's create your account!\n");

    printf("Create Password: ");
    scanf("%6s", enteredPass);

    printf("Enter Username: ");
    scanf("%49s", enteredName);

    printf("Account Created Successfully!\n");
    printf("Welcome %s\n", enteredName);

    bees_Func();
}
return 0;
}

void budget_Bees(void){
    printf("\n------------------------------------------- MENU ------------------------------------------------\n");
    printf("\n1• Check Wallet\n");
    printf("2• Add Money\n");
    printf("3• Savings Pot\n");
    printf("4• Do Payments\n");
    printf("5• View Expenses\n");
    printf("6• Analysis\n");
    printf("7• Exit\n");
}

void bees_Func(void)
{
    do
    {
        budget_Bees();
    printf("Enter your choice(1-7): ");
    scanf("%d", &choice);
    if(choice > 0 && choice < 8){
    switch(choice){
        case 1:
        printf("----------------------------------$ WALLET $-----------------------------------\n");
        printf("Currently ₹%.2f in wallet!", budget);
        break;

        case 2:
        printf("Enter amount to be added in the wallet: ");
        scanf("%f", &amount);
        if(amount < 0)
        {
            printf("Invalid Amount!");
            break;
        }
        else{
        budget += amount;
        printf("Have ₹%.2f in wallet now!", budget);
        break;
            }
        case 3:
        Savings:
        printf("--------------------------------- SAVINGS ------------------------------\n");
        printf("Have ₹%.2f in the Pot\n", savings);
        printf("Add money to Savings?: \n");
        printf("For \"YES\", type 'Y' else 'N': "); 
        scanf(" %c", &ch);
        if(ch == 'Y' || ch == 'y')
        {
            printf("Enter money to add: ");
            scanf("%f", &amount);
            if(amount < 0){
                printf("Invalid Amount!\n");
            }
            else{
            printf("Money is added Successfully!\n");
            savings += amount;
            budget -= amount;
            printf("Have ₹%.2f in the Pot!\n", savings);
            }  
        }
        printf("Want to Withdraw Money from Pot? \n");
        printf("For \"YES\", type 'Y' else 'N': "); 
        scanf(" %c", &ch);
        if(ch == 'Y' || ch == 'y')
        {
            printf("Enter money to Withdraw: ");
            scanf("%f", &withdraw);
            if(withdraw < 0){
                printf("Invalid Amount!\n");
                break;
            }
            else if(withdraw <= savings)
            {
                savings -= withdraw;
                printf("Money has been Withdrawn Successfully!\n");
                printf("Left ₹%.2f in the Pot!", savings);
                budget += withdraw;
            }
            else
            {
            printf("Pot Burst! Don't have enough Savings!");
            }
        }           
        break;

        case 4:
        Transact:
        printf("Purpose of withdrawing money: \n");
        for( int i= 0; i < 5; i++){
            printf("%d• %s\n", i + 1, category[i] );
        }
        printf("Enter your choice(1-5): ");
        scanf("%d", &category_choice);
        if(!(category_choice <= 0 || category_choice > 5))
        {
        printf("Enter the amount: ");
        scanf("%f", &amount);
        if(amount < 0){
                printf("Invalid Amount!\n");
                break;
            }
            else if(amount <= budget)
        {
            budget -= amount;
            printf("Money Transacted!\n");
            printf(" Balance Left: ₹%.2f", budget);
            transact_count ++;
            transact_money[transact_count -1] = amount;
            strcpy(transact_cat[transact_count - 1],category[category_choice - 1]);            
        }
        else
        {
            printf("Budget Burst! Please enter amount within the Budget: \n");
            goto Transact;
        }
        break;
        }
        else 
        {
            printf("Invalid choice!\n");
            goto Transact;
        }

        case 5:
        printf("\n--------------------------------- TRANSACTION HISTORY ---------------------------------\n");       
        if( transact_count != 0)
        {
            printf("You made %d Transaction(s) this month\n", transact_count);
            printf("List-\n");
            for(int i = 0; i < transact_count; i++)
            {
                printf("%d• %s - ₹%.2f\n", i+1, transact_cat[i], *(ptr + i));
            }
        }
        else
        {
            printf("You have made no Transactions yet!\n");
        }
        break;

        case 6:
        printf("-------------------------------------------------- Analysis -----------------------------------------------------\n");
        spent = expense(transact_count, transact_money);

        printf("You have spent Rs. %.2f this month!\n", spent);
        float food_total = 0;
        float travel_total = 0;
        float entertainment_total = 0;
        float shopping_total = 0;
        float others_total = 0;

        for(int i=0; i < transact_count; i++)
        {
        
            if(strcmp( transact_cat[i], "Food") == 0){
                food_total += transact_money[i];
            }
            else if(strcmp( transact_cat[i], "Travel") == 0){
                travel_total += transact_money[i];
            }
            else if(strcmp( transact_cat[i], "Entertainment") == 0){
                entertainment_total += transact_money[i];
            }
            else if(strcmp( transact_cat[i], "Shopping") == 0){
                shopping_total += transact_money[i];
            }
            else if(strcmp( transact_cat[i], "Others") == 0){
                others_total += transact_money[i];
            }
        }
        float highest = food_total;

        if(travel_total > highest)
        highest = travel_total;

        if(entertainment_total > highest)
        highest = entertainment_total;

        if(shopping_total > highest)
        highest = shopping_total;

        if(others_total > highest)
        highest = others_total;
            
        printf("Highest Spending Category:\n");

        if(food_total == highest)
        printf("Food - Rs. %.2f\n", food_total);

        if(travel_total == highest)
        printf("Travel - Rs. %.2f\n", travel_total);

        if(entertainment_total == highest)
        printf("Entertainment - Rs. %.2f\n", entertainment_total);

        if(shopping_total == highest)
        printf("Shopping - Rs. %.2f\n", shopping_total);

        if(others_total == highest)
        printf("Others - Rs. %.2f\n", others_total);

        if(withdraw >= (30 * (withdraw + savings)/100))
        {
            printf("Budget Alert! More than or equal to 30%% of the savings has been withdrawn\n");
        }
        else
        {
            printf("Budget in Control!");
        }
        if((budget + spent) != 0)
        {
        float percent_spent = (spent / (budget + spent)) * 100;

        printf("You have spent %.2f%% of your money this month!\n",
               percent_spent);

        printf("%.2f%% of money left in wallet!\n", 100 - percent_spent);
        }
        else
        {
        printf("No money has been added yet!\n");
        }

        break;

        case 7:
        printf(" Are you sure to exit the application?\n");
        printf("'Y' OR 'N': ");
        scanf(" %c", &ch);
        if(ch == 'Y' || ch == 'y')
        {
            printf("Thankyou for using Budget Bees 🐝!");
            break;
        }
        else
        {
            bees_Func();
        }
    }
}
else
{
    printf("Invalid choice!\n");
}
    
}
while( choice != 7);
}


float expense(int transact_count, float *p)
{
    float sum;
    if(transact_count == 0){
        return 0;
    }
    else
    {
        sum = *(p + transact_count - 1) + expense(transact_count - 1, p);
    }
    return sum;
}