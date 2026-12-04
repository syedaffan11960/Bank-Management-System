#include<stdio.h>
	struct Account
	{
		int accountnumber;
		char name[50];
		char phone[12];
		float balance;
	};
	void saveAccounts(struct Account accounts[], int count)
{
    FILE *fp;

    fp = fopen("accounts.dat", "wb");

    if(fp == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    fwrite(accounts, sizeof(struct Account), count, fp);

    fclose(fp);

    printf("Accounts saved successfully!\n");
}
void loadAccounts(struct Account accounts[], int *count)
{
    FILE *fp;

    fp = fopen("accounts.dat", "rb");

    if(fp == NULL)
    {
        *count = 0;
        return;
    }

    *count = fread(accounts, sizeof(struct Account), 100, fp);

    fclose(fp);

    printf("Accounts loaded successfully!\n");
}
int main()
{
	int choice;
	struct Account accounts[100];
	int count=0;
	loadAccounts(accounts, &count);
	printf("==========================================\n");
	printf("==========BANK MANAGEMENT SYSTEM==========\n");
	printf("==========================================\n");
	
	do
	{
		printf("*************************\n");
		printf("1.Create new account\n");
		printf("2.Display all accounts\n");
		printf("3.search account\n");
		printf("4.Deposit Money\n");
		printf("5.Withdraw Money\n");
		printf("6.check balance\n");
		printf("7.Edit Account\n");
		printf("8.send money\n");
		printf("9.exit\n");
		printf("Enter your choice number 1-9:\n");
		printf("*************************\n");
		scanf("%d",&choice);
		switch(choice)
		{
			case 1:
			{
					
				printf("**********Create New Account**********\n");
				if(count<100)
			{
				
					int newnum;
					int duplicate=0;
					printf("enter account number you want to create for verification:\n");
					scanf("%d",&newnum);
					while(newnum<=0)
					{
						printf("invalid! try again");
						printf("Enter again");
						scanf("%d",&newnum);
					}
				 for(int i = 0; i < count; i++)
                   {
                       if(accounts[i].accountnumber == newnum)
                {
                  duplicate = 1;
                  break;
                }
                     }	
				if(duplicate==0)
				{
					accounts[count].accountnumber=newnum;
				 printf("enter name: ");
				 scanf("%49s",accounts[count].name);
				
				 printf("enter phone number: ");
				 scanf("%11s",accounts[count].phone);
				
				 printf("enter intial deposit ammount: ");
				 scanf("%f",&accounts[count].balance);
				 while(accounts[count].balance<0)
				 {
				 	printf("sorry the ammount cannot be negative! ");
				 	printf("Enter the ammount again!");
				 	scanf("%f",&accounts[count].balance);
				 }
				 count++;
				 printf("\nAccount successfully created!\n");
			    }
			    else
			    {
			    	printf("Sorry account number already exists!\n");
				}
		    }
			    else
			    {
			    	printf("sorry storage is full!\n");
				}
			
				break;
		    }
			case 2:
				printf("**********ALL ACCOUNTS**********\n");
				if(count==0)
			{ 
				printf("no accounts created\n");
			}
				else
				{
					for(int i=0;i<count;i++)
					{
						printf("\nAccounts number:%d\n",accounts[i].accountnumber);
						printf("Name:%s\n",accounts[i].name);
						printf("Phone:%s\n",accounts[i].phone);
						printf("Balance:%.2f\n",accounts[i].balance);
						printf("\n**********************************\n");
					}
				}
				break;
			case 3:
				{
				printf("**********SEARCH ACCOUNT**********\n");
				int searchNum;
				int found = 0;
				printf("Enter the account number\n");
				scanf("%d",&searchNum);
				for(int i=0;i<count;i++)
				{
					if(accounts[i].accountnumber==searchNum)
					{
						printf("account number:%d\n",accounts[i].accountnumber);
						printf("Name:%s\n",accounts[i].name);
						printf("Phone:%s\n",accounts[i].phone);
						printf("Balance:%.2f\n",accounts[i].balance);
						printf("**************************************\n");
						found=1;
						break;
					}
				}
				if(found==0)
				{
					printf("\nAccount Not Found!\n");
					printf("**********************************\n");
				}
				
				break;
			   }
			case 4:
				{
					printf("**********DEPOSIT MONEY**********\n");
				    int accnum;
				    float ammount;
				    int found = 0;
				    printf("Enter the account number you want to make deposit into\n");
				    scanf("%d",&accnum);
				    for(int i=0;i<count;i++)
				    {
				    	if(accounts[i].accountnumber==accnum)
				    	{
				    		printf("current balance:%.2f\n",accounts[i].balance);
				    		printf("Enter the deposit ammount\n");
				    		scanf("%f",&ammount);
				    		if(ammount>0)
				    		{
				    			accounts[i].balance=accounts[i].balance+ammount;
				    			printf("Ammount successfully deposited!\n");
				    			printf("New balance:%.2f\n",accounts[i].balance);
				    			printf("**************************\n");
							}
							else
							{
								printf("Envalid deosit ammount!\n");
								printf("*************************\n");
							}
							found=1;
							break;
						}
					}
					if(found==0)
					{
						printf("Account not found!\n");
						printf("******************\n");
					}
				}
				break;
			case 5:
				{
					printf("**********Withdraw Money**********\n");
			    	int withdrawnum;
				    float ammount;
				    int found=0;
				    printf("Enter the account number\n");
				    scanf("%d",&withdrawnum);
				    for(int i=0;i<count;i++)
				    {
				    	if(accounts[i].accountnumber==withdrawnum)
				    	{
				    		printf("Enter the ammount you want to withdraw\n");
				    		scanf("%f",&ammount);
				    		if(ammount>0&&accounts[i].balance>=ammount)
				    		{
				    			accounts[i].balance=accounts[i].balance-ammount;
				    			printf("Ammount successfully withdraw!\n");
				    			printf("new balance:%.2f\n",accounts[i].balance);
				    			printf("*****************************\n");
							}
							else
							{
								printf("insuficient balance\n");
								printf("********************\n");
							}
							 found=1;
						    break;
						}
					}
					if(found==0)
					{
						printf("account not found!\n");
						printf("********************************\n");
					}
				}
				break;
			case 6:
				{
				printf("**********CHECK BALANCE**********\n");
				int acconum;
				int found=0;
				
				printf("enter your account number\n");
				scanf("%d",&acconum);
				for(int i=0;i<count;i++)
				{
					if(acconum==accounts[i].accountnumber)
					{
						printf("Your Current Balance is:%.2f\n",accounts[i].balance);
						printf("*******************************\n");
						found=1;
						break;
					}
				}
				if(found==0)
				{
					printf("account not found!\n");
					printf("********************\n");
				}
				break;
				}
			case 7:
				{
					printf("**********ACCOUNT EDIT************\n");
					int editnum;
					int found=0;
					printf("Enter your account number\n");
					scanf("%d",&editnum);
					for(int i=0;i<count;i++)
					{
						if(accounts[i].accountnumber==editnum)
						{
							printf("Current name:%s\n",accounts[i].name);
							printf("Current phone:%s\n",accounts[i].phone);
							printf("Enter new name:\n");
							scanf("%49s",accounts[i].name);
							printf("Enter new phone:\n");
							scanf("%11s",accounts[i].phone);
							printf("Updated name:%s\n",accounts[i].name);
							printf("Updated phone:%s\n",accounts[i].phone);
							printf("*******************************\n");
							found=1;
							break;
						}
					}
					if(found==0)
					{
						printf("Account not found!\n");
						printf("*******************\n");
					}
					break;
				}
			case 8:
		    {
			

                          printf("\n========== SEND MONEY ==========\n");
 
                         int senderNum, receiverNum;
                         int senderIndex = -1, receiverIndex = -1;
     float amount;
     
     printf("Enter your account number: ");
     scanf("%d", &senderNum);

     printf("Enter receiver account number: ");
     scanf("%d", &receiverNum);

     for(int i = 0; i < count; i++)
     {
        if(accounts[i].accountnumber == senderNum)
        {
            senderIndex = i;
        }

        if(accounts[i].accountnumber == receiverNum)
        {
            receiverIndex = i;
        }
     }

     if(senderIndex == -1)
     {
        printf("Sender account not found!\n");
     }
     else if(receiverIndex == -1)
     {
         printf("Receiver account not found!\n");
     }
     else if(senderIndex == receiverIndex)
     {
        printf("You cannot send money to your own account!\n");
     }
     else
     {
        printf("Sender Name: %s\n", accounts[senderIndex].name);
        printf("Receiver Name: %s\n", accounts[receiverIndex].name);
        printf("Available Balance: %.2f\n",
               accounts[senderIndex].balance);

        printf("Enter amount to transfer: ");
        scanf("%f", &amount);

        if(amount <= 0)
        {
            printf("Invalid transfer amount!\n");
        }
        else if(accounts[senderIndex].balance >= amount)
        {
            accounts[senderIndex].balance =
            accounts[senderIndex].balance - amount;

            accounts[receiverIndex].balance =
            accounts[receiverIndex].balance + amount;

            printf("\nTransfer successful!\n");
            printf("Amount transferred: %.2f\n", amount);

            printf("Sender's new balance: %.2f\n",
                   accounts[senderIndex].balance);

            printf("Receiver's new balance: %.2f\n",
                   accounts[receiverIndex].balance);
        }
        else
        {
            printf("Insufficient balance!\n");
        }
    }

         break;
			}
			
			case 9:
				{
				   	saveAccounts(accounts, count);
                     printf("\nThank you for using Bank Management System!\n");
                      printf("Have a nice day!\n");
                       break;
 				}
			default:
				printf("Invalid choice,try again!\n");
		}
    } 
	while(choice!=9);
	
	return 0;
}
