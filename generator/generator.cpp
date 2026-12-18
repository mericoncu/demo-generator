#include <fstream>
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>
#include "bibrand2.h"

using namespace std;

/* Small warehouse:
Aisles x slots: 5 x 10, 5 x 25, 10 x 10, 10 x 25


Big warehouse:
10 x 50, 10 x 100, 20 x 50, 20 x 100
*/
/*
Aisles: 5 10 20
Slots: 10 50
Pick Lists: 10 30 50
Items/lists: 5 20 50
Demands: Random Skewed Affine
Versions: 5
*/

int main(int argc, char *argv[]) {
	if(argc < 7){
		cout << "Usage: ./generator <seed> <aisles> <slots> <orders> <items_per_order> <demand_type>" << endl;
		cout << "Example: ./generator 1 5 10 10 5 2" << endl;
		return 1;
	}
	int seed = atoi(argv[1]); //Seed to generate random numbers
	Bibrand bib(seed); //Variable to generate random numbers

	// Create output file
	ofstream fcout;

	//Parameters
	int no_aisles = atoi(argv[2]);
	int no_slots = atoi(argv[3]);
	int dist_aisles = 1;
	int dist_slots = 1;
	int no_items = 2*no_aisles*no_slots;
	int no_orders = atoi(argv[4]);
	int min_itemsPerOrder = atoi(argv[5]);
	int max_itemsPerOrder = min_itemsPerOrder;
	int demType = atoi(argv[6]);

	vector<int> no_itemsPerOrder(no_orders);

	stringstream ssname;
	ssname << "../Instances/SLAP-PRP_A" << no_aisles << "_B" << no_slots << "_O" << no_orders << "_I" << min_itemsPerOrder << "_D" << demType << "_v" << seed << ".txt";
	string name(ssname.str());
	cout << "Creating text file..." << endl;
	cout << name << endl;
	fcout.open( name.c_str() , ios::out );

	// Se houver erro, sai do programa
	if (!fcout.is_open()){
		cout << "ERROR FOUND! File could not be opened" << endl;
		exit(1);
	}

	cout << "Generating instance..." << endl;

	fcout << no_aisles << " " << no_slots << endl;
	fcout << dist_aisles << " " << dist_slots << endl;
	fcout << no_items << endl;
	fcout << no_orders << endl;
	
	for(int i = 0; i < no_orders; i++){
		no_itemsPerOrder[i] = bib.get_rand_ij(min_itemsPerOrder,max_itemsPerOrder);
		fcout << no_itemsPerOrder[i] << " ";
	}
	fcout << endl;

	vector<int> numbers;
	for(int i = 1; i < no_items+1; i++)
		numbers.push_back(i);


    vector< vector<int> > Order(no_orders);
	for(int i = 0; i < no_orders; i++){
		if(demType == 1){
			//Random
			Order[i].resize(no_itemsPerOrder[i]);
			unsigned seed = chrono::system_clock::now().time_since_epoch().count();
			shuffle(numbers.begin(), numbers.end(), default_random_engine(seed));	
			for(int j = 0; j < no_itemsPerOrder[i]; j++){
				Order[i][j] = numbers[j];
				fcout << Order[i][j] << " ";
			}
			fcout << endl;
		}else{
			//Skewed
			int skew1, skew2;
			if(demType == 2) {skew1 = 50; skew2 = 80;}
			else {skew1 = 80; skew2 = 95;}
			
			Order[i].resize(no_itemsPerOrder[i]);
			for(int j = 0; j < no_itemsPerOrder[i]; j++){
				int pick;
				int classe;
				bool invalid;
				do{
					pick = bib.get_rand_ij(1,100);
					invalid = false;
					if(pick <= skew1) classe = 1;
					else if(pick <= skew2) classe = 2;
					else classe = 3;
					
					if(classe == 1) Order[i][j] = bib.get_rand_ij(1,0.2*no_items);
					else if(classe == 2) Order[i][j] = bib.get_rand_ij(0.21*no_items,0.5*no_items);
					else Order[i][j] = bib.get_rand_ij(0.51*no_items,no_items);
					//cout << classe << " " << Order[i][j] << endl;
					for(int k = 0; k < j; k++)
						if(Order[i][k] == Order[i][j]) invalid = true;
				}while(invalid);
				cout << Order[i][j] << " ";
				fcout << Order[i][j] << " ";
			}
			cout << endl;
			fcout << endl;
		}
	}
	


	if(fcout.fail()) {
			cout << "FATAL ERROR!" << endl;
			exit(1);		// Aborta programa
		}

	cout << "Closing file..." << endl;
	fcout.close();
	cout << "Instance succesfully generated!" << endl;

	return 0;
}
