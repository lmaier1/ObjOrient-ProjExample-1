#include "Route.h"

Route::Route(){
  m_name = "Test";
  m_head = nullptr;
  m_tail = nullptr;
  m_size = 0;
  
}

void Route::SetName(string name){
  m_name = name;
}

Route::~Route(){
  Airport *curr = m_head;
  while (curr != nullptr) {
    Airport *next = curr->GetNext();
    delete curr;
    curr = next;
  }
}

void Route::InsertEnd(string code, string name, string city, string country, double north, double west){
  Airport *toAdd = new Airport(code, name, city, country, north, west);

  //either the linked list is empty or not, simple with tail node
  if(m_head == nullptr){
    m_head = toAdd;
    m_tail = toAdd;
  }
  else{
    m_tail->SetNext(toAdd);
    m_tail = toAdd;
  }
  m_size++;
}

void Route::RemoveAirport(int airport){
  if (m_size <= 2 || airport < 0 || airport >= m_size) {
    return;
  }

  Airport *previous = nullptr;
  Airport *current = m_head;
  for (int i = 0; i < airport; i++) {
    previous = current;
    current = current->GetNext();
  }

  if (previous == nullptr) {
    m_head = current->GetNext();
  } else {
    previous->SetNext(current->GetNext());
  }
  if (current == m_tail) {
    m_tail = previous;
  }
  delete current;
  m_size--;
}


string Route::GetName(){
  return m_name;
}

string Route::UpdateName(){
  if (m_head == nullptr || m_tail == nullptr) {
    m_name = "";
    return m_name;
  }
  string start = m_head->GetName();
  string end = m_tail->GetName();
  m_name = start + " to " + end;
  return m_name;
}

int Route::GetSize(){
  return m_size;
}

void Route::ReverseRoute(){

  //copies the reverse list process in the powerpoint
  Airport *curr = m_head;
  Airport *prev = nullptr;
  Airport *next = nullptr;

  //get to end of list
  while(curr != nullptr){
    next = curr->GetNext();
    curr->SetNext(prev);
    prev = curr;
    curr = next;
  }

  m_tail = m_head;
  m_head = prev;
}

Airport* Route::GetData(int index){

  Airport *temp = m_head;
  for(int i =0; i < index; i++){
    temp = temp->GetNext();
  }

  return temp;
}

void Route::DisplayRoute(){
  Airport *temp = m_head;

  for(int i =0; i < m_size; i++){
    cout << i + 1 << ". " << *temp << endl;
    temp = temp->GetNext();
  }
}
