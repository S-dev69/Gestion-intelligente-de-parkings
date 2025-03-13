#ifndef __VILLE_H__
#define __VILLE_H__
#include <vector>
#include <thread>
#include "Parking.h"
#include "Voiture.h"
using namespace std ;

class Ville {
	private :
    	vector<Parking> tab_parkings ;
    	vector<Voiture> tab_voitures ;
    	vector<vector<int>> carte ;
	    vector<thread> tab_threads ;
	public :
    	Ville() ;
    	~Ville() ;
	    vector<Parking> & get_tab_parkings() const ;
    	vector<Voiture> & get_tab_voitures() const ;
    	vector<vector<int>> & get_carte() const ;
	    bool immatExists(string immat) ;
    	string randomImmat() ;
} ;

#endif
