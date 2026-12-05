#include "Navigator.h"


Navigator::Navigator(string filename) {
    m_fileName = filename;
    vector<Airport*> m_airports;
    vector<Route*> m_routes;
}

Navigator::~Navigator() {

    //destruct m_airports
    for (int i = 0; i < int(m_airports.size()); i++) {
        delete m_airports[i];
        m_airports[i] = nullptr;
    }

    m_airports.clear();

    //destruct m_routes
    for (int i = 0; i < int(m_routes.size()); i++) {
        delete m_routes[i];
        m_routes[i] = nullptr;
    }

    m_routes.clear();
}

void Navigator::Start() {
    ReadFile();
    MainMenu();
}

void Navigator::DisplayAirports() {

    for (int i = 0; i< int(m_airports.size()); i++) {
        cout << i + 1 << ". " << *m_airports[i] << endl;;
    }
}

void Navigator::ReadFile() {

    ifstream inputstream;
    inputstream.open(m_fileName);

    //uses multiple getlines to populate variables using delimeter
    string code;
    string name;
    string city;
    string country;
    string north;
    string west;

    //6 getlines for each word in the field
    while (getline(inputstream, code, ',') && getline(inputstream, name, ',') && getline(inputstream, city, ',')
        && getline(inputstream, country, ',') && getline(inputstream, north, ',') && getline(inputstream, west)) {

        m_airports.push_back(new Airport(code, name, city, country, stod(north), stod(west)));
    }

    cout << "Opened File" << endl;
    cout << m_airports.size() << " Airports Loaded" << endl;
    inputstream.close();
    return;
}

void Navigator::InsertNewRoute() {

    //we can store the airports in the route into a vector
    vector<int> airport_indicies;
    int selection = -1;

    do {

        selection = ChooseRoute();

    } while (selection != -1);

    Route *myRoute = new Route();
    int i = 0;

    //adds each selected airport to the route
    while(i < int(airport_indicies.size())){

      string code = m_airports[i]->GetCode();
      string name = m_airports[i]->GetName();
      string city = m_airports[i]->GetCity();
      string country = m_airports[i]->GetCountry();
      double north = m_airports[i]->GetNorth();
      double west = m_airports[i]->GetWest();

      myRoute->InsertEnd(code, name, city, country, north, west);
      cout << "Done building new route named " << myRoute->UpdateName();


      
       i++;
    }


}

void Navigator::MainMenu() {

    int input = -1;

    while (input < 1 || input > 5) {
        cout << "What would you like to do?" << endl;
        cout << "1. Create New Route" << endl;
        cout << "2. Display Route" << endl;
        cout << "3. Remove Airport From Route" << endl;
        cout << "4. Reverse Route" << endl;
        cout << "5. Exit" << endl;

        cin >> input;

        if (input == 1) {
            DisplayAirports();
            InsertNewRoute();
        }



        if (input == 5) {

            cout << "Routes removed from memory" << endl;
            cout << "Deleting Aiports" << endl;
            cout << "Deleting Routes" << endl;

            for (int i = 0; i < int(m_routes.size()); i++) {
                delete m_routes[i];
            }

            for (int i = 0; i < int(m_airports.size()); i++) {
                delete m_airports[i];
            }

            //delete *m_airports;
            cout << "Routes removed from memory" << endl;
            cout << "Deleting Airports" << endl;
            cout << "Deleting Routes" << endl;

            return;
        }



        input = -1;

    }



}

int Navigator::ChooseRoute() {

    cout << "Enter the number of the airport to add to your route: (-1 to end)" << endl;
    int input = -1;

    while (input < 1 || input > 40) {
        cin >> input;
    }

    return input;
}

void Navigator::DisplayRoute() {

}

void Navigator::RemoveAirportFromRoute() {

}double Navigator::RouteDistance(Route*) {
    return 0;
}

void Navigator::ReverseRoute() {

}



