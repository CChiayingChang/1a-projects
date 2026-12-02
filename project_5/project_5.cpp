#include <initializer_list>
#include <iostream>

int main {
  Set my_set {};
  //should print true for now
  std::cout<<my_set.empty ()<<std::endl;
  return 0;
}

// Class declarations
class Set;
class Node;

// Function declarations
// Prints elements of the set (this code is given below) 
std::ostream &operator<<( std::ostream &out, Set const &rhs );

// Class definitions
class Set {
  public:
    // This is new and will be clearly explained
    Set( std::initializer_list<int> initial_values );
    ~Set();

    // The instructions will describe exactly what to do
    Set( Set const &orig );
    Set( Set      &&orig );

    // The instructions will describe exactly what to do
    Set &operator=( Set const &orig );
    Set &operator=( Set      &&orig );

    // Size operations
    bool        empty() const;
    std::size_t size()  const;
        
    // Clear all items out of the set
    void clear();

    // Find the value item in the set
    //  - Return the address of the node if found,
    //    and nullptr otherwise.
    Node *find( int const &item ) const;

    // Insert the item into the set if it
    // is not already in the set.
    //  - Return 1 if the item is new,
    //    and 0 otherwise.
    std::size_t insert( int const &item );


    // Insert all the items in the array
    // from array[begin] to array[end - 1]
    // that are not already in the set.
    //  - Return the number of items inserted
    //    into the set.
    std::size_t insert( int         const array[],
                        std::size_t const begin,
                        std::size_t const end );

    // Remove the item from the set and
    // return the number of items removed.
    std::size_t erase( int const &item );

    // Move any items from 'other', whose values
    // do not appear in 'this', to 'this'.
    // Leave any items that already appear
    // in both sets, in both sets.
    std::size_t merge( Set &other );

    // Set operations (Automatic Assigment)
    Set &operator|=( Set const &other );     // union
    Set &operator&=( Set const &other );     // intersection
    Set &operator^=( Set const &other );     // symmetric difference
    Set &operator-=( Set const &other );     // minus

    // Set operations (Binary)
    Set operator|( Set const &other ) const; // union
    Set operator&( Set const &other ) const; // intersection
    Set operator^( Set const &other ) const; // symmetric difference
    Set operator-( Set const &other ) const; // minus

    // Returns 'true' if 'this' set is a
    // superset of 'other' set; that is,
    // all entries in the 'other' set are
    // also in this set.
    bool operator>=( Set const &other ) const;
    
    // A superset but not equal to.
    bool operator>( Set const &other ) const;

    // Is 'this' a subset of the other set?
    bool operator<=( Set const &other ) const;

    // A subset but not equal to.
    bool operator<( Set const &other ) const;

    bool operator==( Set const &other ) const;
    bool operator!=( Set const &other ) const;
  private:
    Node *p_head_;

  friend std::ostream &operator<<( std::ostream &out, Set const &rhs );
};



//-----------------------------------------------------------

Set::Set (std::initializer_list<int> initial_values)://not on exam
p_head_{nullptr} {
  for (int const &value: initial_values) {
    insert (value);
  }
}

//size operations
bool Set::empty () const {
  if (p_head_==nullptr) return true;
  else return false;
}
std::size_t Set::size () const {
  
}

Set::~Set () {
  p_head_=nullptr;
}

Set::Set (Set const &orig) {

}
Set::Set (Set &&orig) {

}

Set::Set &operator=(Set const &orig) {

}
Set::Set&operator=(Set &&orig) {

} 

//clear out all items of a set
void Set::clear () {

}

// Find the value item in the set
// - Return the address of the node if found, and nullptr otherwise.
Set::Node *find (int const &item) const {

}

// Insert the item into the set if it is not already in the set.
std::size_t Set::insert (int const&item) {
  return 0;
}

// Insert all the items in the array from array[begin] to array[end - 1]
// that are not already in the set. - Return the number of items inserted into the set
std::size_t Set::insert (int const array [], std::size_t const begin, std::size_t const end) {

}

// Remove the item from the set and return the number of items removed.
std::size_t Set::erase (int const &item) {

}

// Move any items from 'other', whose values do not appear in 'this', to 'this'.
// Leave any items that already appear in both sets, in both sets.
std::size_t Set::merge (Set &other) {

}

// Set operations (Automatic Assigment)
Set Set &operator|=( Set const &other ) {// union 
  return *this;
}
Set Set &operator&=( Set const &other ) { // intersection
  return *this;
}
Set Set &operatorˆ=( Set const &other ){ // symmetric difference
  return this;
}
Set Set &operator-=( Set const &other ) { // minus

}
// Set operations (Binary)
Set Set operator|( Set const &other ) const { // union
}
Set operator&( Set const &other ) const { // intersection
}
Set Set operatorˆ( Set const &other ) const { // symmetric difference
}
Set Set operator-( Set const &other ) const { // minus
}
// Returns 'true' if 'this' set is a
// superset of 'other' set; that is,
// all entries in the 'other' set are
// also in this set.
bool Set::operator>=( Set const &other ) const {

}
// A superset but not equal to.
bool Set::operator>( Set const &other ) const {

}
// Is 'this' a subset of the other set?
bool Set::operator<=( Set const &other ) const {

}
// A subset but not equal to.
bool Set::operator<( Set const &other ) const {

}
bool Set::operator==( Set const &other ) const {

}
bool Set::operator!=( Set const &other ) const {

}

bool Set::empty () const {
  return false;
}

std::size_t size() const {
  return 0;
}

Node *find () const {
  return nullptr;
}

Set Set::operator | (Set const &other) const {
  Set result {};
  return result;
}

//------------------------------------------------------------


class Node {
  public:
    Node( int new_value, Node *new_next );
    int   value() const;
    Node *next()  const;

  private:
    int   value_;
    Node *next_;

  // Allow any member function in the class
  // 'Set' to access or modify the member
  // variables of any instance of this class.
  friend class Set;
};

// You are given this function that prints out
// a set to the output stream.
std::ostream &operator<<( std::ostream &out, Set const &rhs ) {
  out << "{";
  
  if ( !rhs.empty() ) {
      out << rhs.p_head_->value();
  
      for ( Node *ptr{ rhs.p_head_->next() }; ptr != nullptr; ptr = ptr->next() ) {
      out << ", " << ptr->value();
      }
  }
  
  out << "}";
  
  return out;
}