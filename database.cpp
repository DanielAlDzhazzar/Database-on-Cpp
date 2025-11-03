#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <istream>
#include <string>

using std::getline;
using namespace std;

class lorry
{
public:
	string name;
	string reg_num;
	string poi;
	double cost;
	double maxt;
	double price;

	lorry(const string& n, const string& truck, const string& date, double h, double d, double p)
	{
		name = n;
		reg_num = truck;
		poi = date;
		cost = h;
		maxt = d;
		price = p;
	}

	void save(ofstream& file) const
	{
		int namesize = name.size();
		int regsize = reg_num.size();
		int poisize = poi.size();

		file.write(reinterpret_cast<const char*>(&namesize), sizeof(int));
		file.write(name.c_str(), namesize);

		file.write(reinterpret_cast<const char*>(&regsize), sizeof(int));
		file.write(reg_num.c_str(), regsize);

		file.write(reinterpret_cast<const char*>(&poisize), sizeof(int));
		file.write(poi.c_str(), poisize);

		file.write(reinterpret_cast<const char*>(&cost), sizeof(bool));
		file.write(reinterpret_cast<const char*>(&maxt), sizeof(double));
		file.write(reinterpret_cast<const char*>(&price), sizeof(double));
	}

	void load(ifstream& file)
	{
		int namesize = 0;
		int regsize = 0;
		int poisize = 0;

		file.read(reinterpret_cast<char*>(&namesize), sizeof(int));
		char* nameBuffer = new char[namesize];
		file.read(nameBuffer, namesize);
		name = string(nameBuffer, namesize);
		delete[] nameBuffer;

		file.read(reinterpret_cast<char*>(&regsize), sizeof(int));
		char* addrBuffer = new char[regsize];
		file.read(addrBuffer, regsize);
		reg_num = std::string(addrBuffer, regsize);
		delete[] addrBuffer;

		file.read(reinterpret_cast<char*>(&poisize), sizeof(int));
		char* dateBuffer = new char[poisize];
		file.read(dateBuffer, poisize);
		poi = std::string(dateBuffer, poisize);
		delete[] dateBuffer;

		file.read(reinterpret_cast<char*>(&cost), sizeof(bool));
		file.read(reinterpret_cast<char*>(&maxt), sizeof(double));
		file.read(reinterpret_cast<char*>(&price), sizeof(double));
	}

	void display() const
	{
		cout << "\nName: " << name << endl;
		cout << "Registration number: " << reg_num << endl;
		cout << "Destination point: " << poi << endl;
		cout << "Maximum load: " << maxt << endl;
		cout << "Cost of single shipment: " << cost << endl;
		cout << "Full price: " << price << endl;
	}
};



void quicksort(vector<lorry>& truck, int L, int R)
{
	int i, j, mid;
	double piv;

	i = L;
	j = R;
	mid = L + (R - L) / 2;
	piv = truck[mid].cost;

	while (i <= j)
	{
		while (truck[i].cost < piv)
		{
			i++;
		}

		while (truck[j].cost > piv)
		{
			j--;
		}

		if (i <= j)
		{
			#pragma omp critical
			{
				swap(truck[i].cost, truck[j].cost);
				i++;
				j--;
			}
		}
	}

	if (L < j)
	{
		#pragma omp task
		quicksort(truck, L, j);
	}

	if (i < R)
	{
		#pragma omp task
		quicksort(truck, i, R);
	}
}

vector<lorry> searchByReg(const vector<lorry>& truck, const string& reg_num)
{
	vector<lorry> result;
	for (const auto& lorry : truck)
	{
		if (lorry.reg_num == reg_num)
		{
			result.push_back(lorry);
		}
	}
	return result;
}

void border() 
{
	cout << "\n--------------------------------------------------\n";
}

int main()
{
	char open;
	char op;
	char op2;
	int op3;
	char op4;
	char op5;

	int n = 0;
	int n2 = 1;
	int n3 = 1;
	int n4 = 1;
	vector<lorry> truck;

	border();
	cout << "Enter number of trucks:\n";
	cin >> n;
	cin.ignore(numeric_limits<streamsize>::max(), '\n');

	for (int i = 0; i < n; i++)
	{
		string name;
		string reg_num;
		string poi;
		double cost;
		double price;
		double maxt;

		cout << "\nEnter " << i + 1 << " lorry's name:\n";
		getline(std::cin, name);

		cout << "Enter lorry's registration number:\n";
		getline(std::cin, reg_num);

		cout << "Enter destination point:\n";
		getline(std::cin, poi);

		cout << "Enter lorry's max load:\n";
		cin >> maxt;

		cout << "Enter cost of single shipment:\n";
		cin >> cost;

		cout << "Enter full price:\n";
		cin >> price;

		truck.push_back(lorry(name, reg_num, poi, cost, maxt, price));

		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}

	quicksort(truck, 0, truck.size() - 1);

	auto min_cost_lorry = *std::min_element(truck.begin(), truck.end(), [](const lorry& a, const lorry& b)
	{
		return a.cost < b.cost;
	});
	auto min_cost = min_cost_lorry.cost;

	ofstream sfile("truck.bin", ios::binary);
	for (const auto& lorry : truck)
	{
		lorry.display();
		if (lorry.maxt >= 2 && lorry.cost == min_cost)
		{
			lorry.save(sfile);
		}
	}

	sfile.close();
	border();
	cout << "\nDo you want to open file? Y/N\n\n";
	cin >> open;

	if (open == 'Y' || open == 'y')
	{
		ifstream sfile("truck.bin", ios::binary);
		while (!sfile.eof())
		{
			lorry d("", "", "", 0, 0, 0);
			d.load(sfile);
			d.display();
		}
		sfile.close();
	}
	border();
	cout << "\nDo you wish to search? Y/N\n\n";
	cin >> op;

	vector<lorry> result;

	if (op == 'Y' || op == 'y')
	{
		for (int i = 0; i < n2; i++)
		{
			for (int j = 0; j < n4; j++)
			{
				string sreg;
				border();
				cout << "\nEnter lorry's registration number to search: ";
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				getline(cin, sreg);
				result = searchByReg(truck, sreg);

				if (result.empty())
				{
					cout << "\nNo lorry`s found, do you wish to try again?Y/N\n\n";
					cin >> op5;

					if (op5 == 'Y' || op5 == 'y')
					{
						n4++;
					}

					else
					{
						return 0;
					}
				}
			}

			cout << "\nSearch result: " << endl;

			for (auto& result : result)
			{
				result.display();

				for (int i = 0; i < n3; i++)
				{
					border();
					cout << "\nDo you wish to change info:\n1.Delete\n2.Change\n3.Nothing\n\n";
					cin >> op3;
					cout << endl;

					switch (op3)
					{
						case 1:
						{
							truck.erase(truck.begin() + i);
							break;
						}

						case 2:
						{
							string name;
							string reg_num;
							string poi;
							double cost;
							double price;
							double maxt;

							cin.ignore(numeric_limits<streamsize>::max(), '\n');

							cout << "\nEnter lorry's name:\n";
							getline(std::cin, name);

							cout << "Enter lorry's registration number:\n";
							getline(std::cin, reg_num);

							cout << "Enter destination point:\n";
							getline(std::cin, poi);

							cout << "Enter lorry's max load:\n";
							cin >> maxt;

							cout << "Enter cost of single shipment:\n";
							cin >> cost;

							cout << "Enter full price:\n";
							cin >> price;

							truck[i] = lorry(name, reg_num, poi, cost, maxt, price);

							cin.ignore(numeric_limits<streamsize>::max(), '\n');
							break;
						}

						case 3:
						{
							break;
						}

					}
				
					border();
					cout << "\nDo you wish to choose anouther operation? Y/N\n\n";
					cin >> op4;

					if (op4 == 'Y' || op4 == 'y')
					{
						n3++;
					}

					else
					{
						break;
					}
				}
			}

			border();
			cout << "\nDo you wish to search for another one? Y/N\n\n";
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cin >> op2;

			if (op2 == 'Y' || op2 == 'y')
			{
				n2++;
			}
		}
	}

	else
	{
		return 0;
	}

}