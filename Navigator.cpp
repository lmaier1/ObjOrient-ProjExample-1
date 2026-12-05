#include "Navigator.h"
#include <limits>


Navigator::Navigator(string filename) {
    m_fileName = filename;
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
    int selection;

    do {
        selection = ChooseAirport();
        if (selection != -1) {
            airport_indicies.push_back(selection);
        }
    } while (selection != -1);

    if (int(airport_indicies.size()) < ROUTE_MIN) {
        cout << "A route requires at least two airports." << endl;
        return;
    }

    Route *myRoute = new Route();

    //adds each selected airport to the route
    for (int i = 0; i < int(airport_indicies.size()); i++) {
        int airport_index = airport_indicies[i];

        string code = m_airports[airport_index]->GetCode();
        string name = m_airports[airport_index]->GetName();
        string city = m_airports[airport_index]->GetCity();
        string country = m_airports[airport_index]->GetCountry();
        double north = m_airports[airport_index]->GetNorth();
        double west = m_airports[airport_index]->GetWest();

        myRoute->InsertEnd(code, name, city, country, north, west);
    }

    cout << "Done building new route named " << myRoute->UpdateName() << endl;
    m_routes.push_back(myRoute);
}

void Navigator::MainMenu() {

    while (true) {
        cout << "What would you like to do?" << endl;
        cout << "1. Create New Route" << endl;
        cout << "2. Display Route" << endl;
        cout << "3. Remove Airport From Route" << endl;
        cout << "4. Reverse Route" << endl;
        cout << "5. Exit" << endl;

        int input;
        if (!(cin >> input)) {
            if (cin.eof()) {
                return;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a menu option from 1 to 5." << endl;
            continue;
        }

        switch (input) {
        case 1:
            DisplayAirports();
            InsertNewRoute();
            break;
        case 2:
            DisplayRoute();
            break;
        case 3:
            RemoveAirportFromRoute();
            break;
        case 4:
            ReverseRoute();
            break;
        case 5:
            return;
        default:
            cout << "Please enter a menu option from 1 to 5." << endl;
            break;
        }
    }
}

int Navigator::ChooseRoute() {
    for (int i = 0; i < int(m_routes.size()); i++) {
        cout << i + 1 << ". " << m_routes[i]->GetName() << endl;
    }

    cout << "Enter the route number to select (-1 to cancel):" << endl;
    int input = 0;
    while (input != -1 && (input < 1 || input > int(m_routes.size()))) {
        if (!(cin >> input)) {
            if (cin.eof()) {
                return -1;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            input = 0;
            cout << "Please enter a listed route number or -1 to cancel." << endl;
        }
    }

    return input == -1 ? -1 : input - 1;
}

int Navigator::ChooseAirport() {
    cout << "Enter the number of the airport to add to your route: (-1 to end)" << endl;
    int input = 0;
    while (input != -1 && (input < 1 || input > int(m_airports.size()))) {
        if (!(cin >> input)) {
            if (cin.eof()) {
                return -1;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            input = 0;
            cout << "Please enter a listed airport number or -1 to end." << endl;
        }
    }
    return input == -1 ? -1 : input - 1;
}

void Navigator::DisplayRoute() {
    if (m_routes.empty()) {
        cout << "No routes available to display." << endl;
        return;
    }
    int selection = ChooseRoute();
    if (selection == -1) {
        return;
    }
    Route *route = m_routes[selection];
    cout << route->GetName() << endl;
    route->DisplayRoute();
    cout << "Total distance: " << RouteDistance(route) << " miles" << endl;
}

void Navigator::RemoveAirportFromRoute() {
    if (m_routes.empty()) {
        cout << "No routes available to modify." << endl;
        return;
    }
    int selection = ChooseRoute();
    if (selection == -1) {
        return;
    }
    Route *route = m_routes[selection];
    if (route->GetSize() <= ROUTE_MIN) {
        cout << "A route must contain at least two airports." << endl;
        return;
    }

    route->DisplayRoute();
    cout << "Enter the airport number to remove (1-" << route->GetSize() << "):" << endl;
    int airport = 0;
    while (airport < 1 || airport > route->GetSize()) {
        if (!(cin >> airport)) {
            if (cin.eof()) {
                return;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            airport = 0;
            cout << "Please enter a listed airport number." << endl;
        }
    }
    route->RemoveAirport(airport - 1);
    route->SetName(route->UpdateName());
    cout << "Updated route: " << route->GetName() << endl;
}

double Navigator::RouteDistance(Route *route) {
    double distance = 0;
    for (int i = 1; i < route->GetSize(); i++) {
        Airport *previous = route->GetData(i - 1);
        Airport *current = route->GetData(i);
        distance += CalcDistance(previous->GetNorth(), previous->GetWest(),
                                 current->GetNorth(), current->GetWest());
    }
    return distance;
}

void Navigator::ReverseRoute() {
    if (m_routes.empty()) {
        cout << "No routes available to reverse." << endl;
        return;
    }
    int selection = ChooseRoute();
    if (selection == -1) {
        return;
    }
    Route *route = m_routes[selection];
    route->ReverseRoute();
    route->SetName(route->UpdateName());
    cout << "Reversed route: " << route->GetName() << endl;
}



