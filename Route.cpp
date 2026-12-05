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
  Airport *prev = m_head;

  while(curr != nullptr){
    prev = curr;
    curr = curr->GetNext();
    delete m_head;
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
}

void Route::RemoveAirport(int airport){

  //case where airport is position 1
  if(airport == 0){
    Airport *temp = m_head;
    m_head = m_head->GetNext();
    delete temp;
  }

  //case where airport is at end of the list 
  else if(airport == (m_size-1)){
    
      Airport* curr = m_head;
      Airport* prev = m_head;

      while (curr != nullptr) {
          prev = curr;
          curr = prev->GetNext();
      }

      delete curr;
      prev->SetNext(nullptr);
  }
  //case where airport is in middle of list 
  else {

      Airport* curr;
      Airport* prev;

      for (int i = 0; i < airport; i++) {
          prev = curr;
          curr = prev->GetNext();
      }

      prev->SetNext(curr->GetNext());
      delete curr;
      return;
  }
  
}


string Route::GetName(){
  return m_name;
}

string Route::UpdateName(){
  
  string start = m_head->GetName();
  string end = m_tail->GetName();
 
  return start + " to " + end;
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
    cout << temp << endl;;
    temp = temp->GetNext();
  }
}
