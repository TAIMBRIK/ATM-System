#include<iostream>
#include<vector>
#include<string>
#include<fstream>
#include<iomanip>
using namespace std;
enum atm_main { quick = 1, normal = 2, deposite=3,check=4,logout=5};
enum the_case_of_quick{townty=1,fifty=2,one_h=3,two_h=4,fou_h=5,six_h=6,eghit_h=7,thousnd=8,exite=9};
struct read_client { string account_number; string pincod; string name; string phone; int number; bool chang_mark = false; };
vector<string>splite(string name,string deamtet="#||#") {
	string world ;
	vector<string>vx;
	int postion = 0;
	while ((postion = name.find(deamtet)) != std::string::npos) {
		
			world = name.substr(0, postion);
			vx.push_back(world);
		name.erase(0, postion + deamtet.length());
	}
	if (name != "") {
		vx.push_back(name);
	}
	return vx;

}
read_client loade_date_from_vector(string s1) {
	read_client client;
	vector<string>vx = splite(s1);
	if (vx.size() < 5) {
		return client;
	}
	client.account_number = vx[0];
	client.pincod = vx[1];
	client.name = vx[2];
	client.phone = vx[3];
	client.number = stoi(vx[4]);
	return client
		;
}
vector<read_client>read_file_to_client() {
	fstream myfile;
	string line;
	vector < read_client>vx;
	read_client client;
	myfile.open("client.txt", ios::in);
	if (myfile.is_open()) {
		while (getline(myfile, line)) {
			if (line.empty()) {
				continue;
			}
				client = loade_date_from_vector(line);
			vx.push_back(client);
		}
	}
	myfile.close();
	return vx;
}
bool find_account_number_of_client(string pincode,vector < read_client> vx) {
	
	for (read_client& client : vx) {
		if (client.account_number == pincode) {
			return 1;
		}
	}
	return 0;
}
bool find_pincode_of_client(string person, vector < read_client>& vx) {
	for (read_client& clinte : vx) {
		if (clinte.pincod == person) {
			return 1;

		}
	}
	return 0;
}
short total_balance(string persone,vector < read_client> vx) {
	for (read_client client : vx) {
		if (persone==client.account_number) {
			return client.number;
			
		}
	}

}
string convert_vector_to_line( read_client client){
	string world;
	world += client.account_number + "#||#";
	world += client.pincod + "#||#";
	world += client.name + "#||#";
	world += client.phone + "#||#";
	world += to_string(client.number);
	return world;
}
vector<read_client >save_info(vector<read_client>&vx) {
	fstream myfile;
	myfile.open("client.txt", ios::out);
	if (myfile.is_open()) {
		for (read_client clinet : vx) {
			if (clinet.chang_mark == false) {
				myfile<<convert_vector_to_line(clinet)<<endl;
			}
		}
		myfile.close();
	}

	return vx;
}
void quick_w(read_client& client) {
	vector<read_client>vx = read_file_to_client();
	short choose;
	char tran;
	cout << "===========================================================\n";
	cout << "\tQuick Withdraw.\n";
	cout << "===========================================================\n";
	cout << "\t[1] 20.";
	cout << "\t\t\t[2] 50.";
	cout << endl;
	cout << "\t[3] 100.";
	cout << "\t\t[4] 200.";
	cout << endl;
	cout << "\t[5] 400.";
	cout << "\t\t[6] 600.";
	cout << endl;
	cout << "\t[7] 800.";
	cout << "\t\t[8] 1000.";
	cout << endl;
	cout << "\t[9] Exite.\n\n";
	cout << "Your Balance is : "<< total_balance(client.account_number, vx) << endl;
	cout << "Choose what to withdraw from [1] to [8] :";
	cin >> choose;
	while (choose < 1 || choose>9) {
		cout << "Choose what to withdraw from [1] to [8] :";
		cin >> choose;
	}
	switch (the_case_of_quick(choose))
	{
	case the_case_of_quick::townty:
	{
		cout << "Are you sure you want to do this transaction [ y / n ] ? ";
		cin >> tran;
		if (tran == 'y' || tran == 'Y') {
			
				if (find_account_number_of_client(client.account_number, vx)) {
					if (client.number < 20) {
						cout << "the amount exceede your balance , make anthor choose.\n";
						
						return;
					}
					if (client.number >= 20) {
						
						for (read_client& cl : vx) {
							if (cl.account_number == client.account_number) {
								client.number -= 20;
								cl.number = client.number;
								save_info(vx);
								cout << "Done Successfuly . New Balance is :" << client.number;
								break;
							}
						}
						
						
						break;
					}
				}
				
			
		}
		cout << "\npress any key to go back to the main menue...";
		system("pause>0");
		break;
	}
	case the_case_of_quick::fifty: {
		cout << "Are you sure you want to do this transaction [ y / n ] ? ";
		cin >> tran;
		if (tran == 'y' || tran == 'Y') {
			
			if (find_account_number_of_client(client.account_number, vx)) {
				if (client.number < 50) {
					cout << "the amount exceede your balance , make anthor choose.\n";
					
					return;
				}
				if (client.number >=50) {
					for (read_client& cl : vx) {
						if (cl.account_number == client.account_number) {
							client.number -= 50;

							cl.number = client.number;
							save_info(vx);
							cout << "Done Successfuly . New Balance is :" << client.number;
							break;
						}
					}
					
					break;
				}
			}
			
		}
		
		break;
	}
	case the_case_of_quick::one_h:
	{
		cout << "Are you sure you want to do this transaction [ y / n ] ? ";
		cin >> tran;
		if (tran == 'y' || tran == 'Y') {
			
			if (find_account_number_of_client(client.account_number, vx)) {
				if (client.number < 100) {
					cout << "the amount exceede your balance , make anthor choose.\n";
					
					return;
				}
				if (client.number >=100) {
					for (read_client& cl : vx) {
						if (cl.account_number == client.account_number) {
							client.number -= 100;

							cl.number = client.number;
							save_info(vx);
							cout << "Done Successfuly . New Balance is :" << client.number;
							break;
						}
					}
				
					
					break;
				}

			}
		}
		
		break;
	}
	case the_case_of_quick::two_h:{
		cout << "Are you sure you want to do this transaction [ y / n ] ? ";
		cin >> tran;
		if (tran == 'y' || tran == 'Y') {
			
			if (find_account_number_of_client(client.account_number, vx)) {
				if (client.number < 200) {
					cout << "the amount exceede your balance , make anthor choose.\n";
					
					return;
				}
				if (client.number >=200) {
					for (read_client& cl : vx) {
						if (cl.account_number== client.account_number) {
							client.number -= 200;

							cl.number = client.number;
							save_info(vx);
							cout << "Done Successfuly . New Balance is :" << client.number;
							break;
						}
					}
					
					
					break;
				}

			}
		}
		
		break;
	}
	case the_case_of_quick::fou_h:
	{
		cout << "Are you sure you want to do this transaction [ y / n ] ? ";
		cin >> tran;
		if (tran == 'y' || tran == 'Y') {
			
			if (find_account_number_of_client(client.account_number, vx)) {
				if (client.number < 400) {
					cout << "the amount exceede your balance , make anthor choose.\n";
					
					return;
				}
				if (client.number >=400) {
					for (read_client& cl : vx) {
						if (cl.account_number == client.account_number) {
							client.number -= 400;

							cl.number = client.number;
							save_info(vx);
							cout << "Done Successfuly . New Balance is :" << client.number;
							break;
						}
					}
				
					
					break;
				}
			}
		}
	
		break;
	}
	case the_case_of_quick::six_h:{
		cout << "Are you sure you want to do this transaction [ y / n ] ? ";
		cin >> tran;
		if (tran == 'y' || tran == 'Y') {
			
			if (find_account_number_of_client(client.account_number, vx)) {
				if (client.number < 600) {
					cout << "the amount exceede your balance , make anthor choose.\n";
					
					break;
				}
				if(client.number>600){
					for (read_client& cl : vx) {
						if (cl.account_number == client.account_number) {
							client.number -= 600;
							cl.number = client.number;
							save_info(vx);
							cout << "Done Successfuly . New Balance is :" << client.number;
							break;
						}
					}
					
					
					break;
				}
			}
		}
	
		break;
	}
	case the_case_of_quick::eghit_h:{
		cout << "Are you sure you want to do this transaction [ y / n ] ? ";
		cin >> tran;
		if (tran == 'y' || tran == 'Y') {
			
			if (find_account_number_of_client(client.account_number, vx)) {
				if (client.number <800) {
					cout << "the amount exceede your balance , make anthor choose.\n";
					
					break;
				}
				if (client.number >=800) {
					for (read_client& cl : vx) {
					if (cl.account_number == client.account_number) {
							client.number -= 800;

							cl.number = client.number;
							save_info(vx);
							cout << "Done Successfuly . New Balance is :" << client.number;
							break;
						}
					}
					
					
					
					break;
				}
			}
			
		}
		
		break;
	}
	case the_case_of_quick::thousnd:{
		cout << "Are you sure you want to do this transaction [ y / n ] ? ";
		cin >> tran;
		if (tran == 'y' || tran == 'Y') {
			if (find_account_number_of_client(client.account_number, vx)) {
				if (client.number < 1000) {
					cout << "the amount exceede your balance , make anthor choose.\n";
					
					break;
				}
				if (client.number > 1000) {
					for (read_client& cl : vx) {
						if (cl.account_number == client.account_number) {
							client.number -= 1000;

							cl.number = client.number;
							save_info(vx);
							cout << "Done Successfuly . New Balance is :" << client.number;
							break;
						}
					}
					

					
				
					break;
				}
			}
		}
	
		break;
	}
	case the_case_of_quick::exite: {
		
		break; }
	}
}
void normal_quick(read_client& clinet) {
	int number;
	char tran;
	system("cls");
	cout << "======================================================================\n";
	cout << "\t\tNormal Withdraw Screen.\n";
	cout << "======================================================================\n";
	cout << "Enter an amount  multiple of 5's :";
	cin >> number;
	vector<read_client>vx = read_file_to_client();
	while (number < 0) {
		cout << "Enter an amount  multiple of 5's :";
		cin >> number;
	}
		if (find_account_number_of_client(clinet.account_number, vx)) {
			while (number % 5 != 0) {
				cout << "Enter an amount  multiple of 5's :";
				cin >> number;
				if (number % 5 == 0) {
					cout << "Are you sure you want to do this transaction [ y / n ] ? ";
					cin >> tran;
					if (tran == 'y' || tran == 'Y') {
						if (clinet.number < number) {
							cout << "the amount exceede your balance , make anthor choose.\n";
							
							return;
						}
						if (clinet.number >= number) {
							for (read_client& cl : vx) {
								if (cl.account_number == clinet.account_number) {
									clinet.number -= number;
									cl.number = clinet.number;
									save_info(vx);
									break;
								}
							}
							
							
							cout << "\nDone Successfuly . New Balance is :" << clinet.number;
							
							return;
						}
					}
				}
			}
			if (number % 5 == 0) {
				cout << "Are you sure you want to do this transaction [ y / n ] ? ";
				cin >> tran;
				if (tran == 'y' || tran == 'Y') {
					if (clinet.number < number) {
						cout << "the amount exceede your balance , make anthor choose.\n";
						
						return;
					}
					if (clinet.number >= number) {
						for (read_client& cl : vx) {
							if (cl.account_number == clinet.account_number) {
								clinet.number -= number;
								cl.number = clinet.number;
								save_info(vx);
								cout << "\nDone Successfuly . New Balance is :" << clinet.number;

								
								break;
							}
						}
						
						
						
					}
				}
			}
			
		}
		
		
	
}
void deposite_fun(read_client& clinet) {
	int number;
	char chrachter;
	vector<read_client>vx = read_file_to_client();
	cout << "==============================================================\n";
	cout << "\tDeposite.\n";
	cout << "==============================================================\n";
	cout << "Enter the positve Deposite amounte : ";
	cin >> number;
	while (number < 0) {
		cout << "Enter the positve Deposite amounte : ";
		cin >> number;
	}
	{
		cout << "Are you sure you want to prefomrms this transaction [ y / n ] :";
		cin >> chrachter;
		if (chrachter == 'y' || chrachter == 'Y') {
			for (read_client& cl : vx) {
				if (cl.account_number == clinet.account_number) {
					clinet.number += number;

					cl.number = clinet.number;
					save_info(vx);

					break;
				}
			}
		
			
			
		}
	}
}
void chech_balance_fun(read_client& client) {
	cout << "===========================================================\n";
	cout << "\t \t check balance screen .\n";
	cout << "===========================================================\n";
	cout << "your Balance is :" << client.number;
}
void print_atm_main_menue_screen(read_client& client) {
	int chose;
	do{
	system("cls");
	cout << "=========================================\n";
	cout << "\tATM Main Menue Screen .\n";
	cout << "=========================================\n";
	cout << "[ 1 ] Quick withdraw ." << endl;
	cout << "[ 2 ] Normal withdraw ." << endl;
	cout << "[ 3 ] Deposite ." << endl;
	cout << "[ 4 ] Check Balance ." << endl;
	cout << "[ 5 ] Logout ." << endl;
	cout << "=================================================\n";
	
	
		cin >> chose;
		switch (atm_main(chose)) {
		case atm_main::quick: {
			system("cls");
			quick_w(client);
			cout << "\npress any key to go back to the main menue...";
			system("pause>0");
			break;
		}
		case atm_main::normal: {
			system("cls");
			normal_quick(client);
			cout << "\npress any key to go back to the main menue...";
			system("pause>0");
			break;
		}
							 
		case atm_main::deposite: {
			system("cls");
			deposite_fun(client);
			cout << "\npress any key to go back to the main menue...";
			system("pause>0");
			break;
		}
		case atm_main::check: {
			system("cls");
			chech_balance_fun(client);
			cout << "\npress any key to go back to the main menue...";
			system("pause>0");
			break;
		}
		case atm_main::logout: {
			system("cls");
			return ;
		}
		}
	} while (atm_main(chose) != atm_main::logout);
}

void print_login_screen() {
	string person;

	vector<read_client>vx = read_file_to_client();
	string pincode;
	cout << "-----------------------------------------------\n";
	cout << "\tLogin Secreen.\n";
	cout << "_______________________________________________\n";
	cout << "Enter Acount Number ?\n ";
	cin >> person;
	cout << "Enter pincode ? \n";
	cin >> pincode;
	while (find_account_number_of_client(person, vx) != 1 || find_pincode_of_client(pincode, vx) != 1) {
		cout << "Invalibal account number / pincode ." << endl;
		cout << "Enter Acount Number ?\n ";
		cin >> person;
		cout << "Enter pincode ? \n";
		cin >> pincode;
	}
	for (read_client& client : vx) {
		if (client.account_number == person && client.pincod == pincode) {
			print_atm_main_menue_screen(client);
			break;
		}
	}
}
int main() {
	print_login_screen();
	return 0;
}