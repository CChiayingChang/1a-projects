#include <initializer_list>
#include <iostream>
#include <cassert>

// Class declarations
class Set;
class Node;
int main ();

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
    Set &operator=( Set const &rhs );//changed from orig to rhs
    Set &operator=( Set      &&rhs );//changed orig to rhs

    // Size operations
    bool        empty() const;
    std::size_t size()  const;
        
    // Clear all items out of the set
    void popfront ();//added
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

    Node *head ();//added
  private:
    Node *p_head_;

  friend std::ostream &operator<<( std::ostream &out, Set const &rhs );
};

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


/////////////////////////////project work set/////////////////////////////////////////////////////////////////////////
//constructor
//not on exam
Set::Set (std::initializer_list<int> initial_values)://<int> means initializer list of integer values
p_head_{nullptr} {
  for (int const &value: initial_values) {
    insert (value);
  }
}

//size operations
//checks if the set is empty or not
bool Set::empty () const {
  if (p_head_==nullptr) return true;
  else return false;
}
//number of objects in the set
std::size_t Set::size () const {
  std::size_t counter {};
  if (p_head_==nullptr) return 0;
  Node *search {p_head_};
  while (search!=nullptr) {
    counter++;
    search=search->next_;
  }
  return counter;
}

// Find the value item in the set - Return the address of the node if found, and nullptr otherwise.
Node *Set::find (int const &item) const {
  if (p_head_==nullptr) return nullptr;
  Node *search {p_head_};
  while (search!=nullptr && search->value_!=item) {//stops before the node containing value so it stores the address
    search=search->next_;
  }
  return search;
}

// Insert the item into the set if it is not already in the set.
std::size_t Set::insert (int const&item) {
  if (find (item)!=nullptr) return 0;
  else {
   p_head_=new Node (item, p_head_);//inserts at front of list
   return 1;
  }
}

//clear out all items of a set
void Set::popfront () {//delete first item in list
  if (!empty ()) {
    Node *p_head_old_ {p_head_};//temp value storing the address of 1st item
    p_head_=p_head_->next_;//sets head to the 2nd item address
    delete p_head_old_;//free up memory that used to hold 1st item
    p_head_old_=nullptr;
  }
}
void Set::clear () {
  Node *index {p_head_};
  while (p_head_!=nullptr) {//loops through all the items in the list until the end
    popfront ();
  }
  p_head_=nullptr;
}

Set::~Set () {//destructor
  clear ();
}

Set::Set (Set const &orig) : Set {} {//copy constructor-->have to add : Set {} bc making new Set before function starts
  //(otherwise the copy will go out of scope as soon as function ends)
  for (Node *ptr {orig.p_head_}; ptr!=nullptr; ptr=ptr->next_) {//loops thru original set
    insert (ptr->value_);
  }
}

Set::Set (Set &&orig) ://move constructor/
  p_head_{nullptr} {
    std::swap(p_head_, orig.p_head_);
  }

Set &Set::operator=(Set const &rhs) {//assignment operator
  if (this==&rhs)return *this;
  clear ();
  if (rhs.p_head_==nullptr) return *this;//if other is empty just return empty
  Node *ptr {rhs.p_head_};
  for (; ptr->next_!=nullptr; ptr=ptr->next_) {//does not copy the last value
    insert (ptr->value_);
  }
  insert (ptr->value_);//takes care of the last value
  return *this;
}

//when equal, creates temp variable that will be destroyed with the new value, so just
//swap this with the value that's gonna be destroyed
Set &Set::operator=(Set &&rhs) {//move operator/move assignment operator
  std::swap (p_head_, rhs.p_head_);
  return *this;
} 

// // Insert all the items in the array from array[begin] to array[end - 1]
// // that are not already in the set. - Return the number of items inserted into the set
std::size_t Set::insert (int const array [], std::size_t const begin, std::size_t const end) {
  std::size_t num_success {};
  for (std::size_t i {begin}; i<end; i++) {
    if (find (array[i])==nullptr) num_success++;
    insert (array[i]);
  }
  return num_success;
}

// // Remove the item from the set and return the number of items removed.
//////////////////////////////////////need to deallocate memory???????????///////////
std::size_t Set::erase (int const &item) {
  Node *address {find (item)};//finds address of item
  if (address==nullptr) {
    return 0;//return 0 if it's not in the set
  }
  if (address==p_head_) {
    popfront ();//if the value is the first node just popfront
    return 1;
  }
  Node *before_address {p_head_};
  // //this will find address of the node before the node to be removed
  while (before_address->next_!=address) {
    before_address=before_address->next_;
  }
  Node *temp {address};//stores address of address temporarily so no leaked memory
  before_address->next_=address->next_;
  delete address;
  address=nullptr;
  return 1;
}

// Move any items from 'other', whose values do not appear in 'this', to 'this'.
// Leave any items that already appear in both sets, in both sets. adds to front of list
std::size_t Set::merge (Set &other) {
  if (other.p_head_==p_head_) {//if you call it on itself
    return 0;
  }
  std::size_t num_move {};
  if (other.empty ()==true) return 0;//if the one you're trying to add on is 0 nothing happens
  else if (empty()==true) {//if this one is empty
    std::swap (p_head_, other.p_head_);//just swap the two
    return size ();
  } else { 
    Node *index {other.p_head_};
    while (index!=nullptr) {//loops through (other)
      if (other.size ()==1 && find (index->value_)==nullptr) {//if theres only 1 more node left in (other)
        Node *p_head_old_{p_head_};
        p_head_=index;
        index->next_=p_head_old_;
        p_head_old_=nullptr;
        other.p_head_=nullptr;
        num_move++;
        return num_move;
      }
      Node *temp {index};//the current node we will work with
      //have separate variables for one were working with and next one we will work with cause we might move (other) node to (this), and then it will
      //loop through (this) when we do index=index->next_, but we want it to loop through (other)
      index=index->next_;//increments to address of the next node we will test
      if (find (temp->value_)==nullptr) {//if it is not in (this) then start moving nodes
        Node *p_head_old_ {p_head_};//temp stores the address of 1st node (this)
        if (temp==other.p_head_) {//if the object you want to move is the first node of (other)->deals with other.p_head_
          p_head_=temp;
          other.p_head_=temp->next_;//other skips over the node to be moved
          temp->next_=p_head_old_;
          p_head_old_=nullptr;
          num_move++;
        } else {
          Node *other_before {other.p_head_};
        //  //find address of node before value to be removed (other)
          while (other_before->next_!=temp) other_before=other_before->next_;
          p_head_=temp;//p_head (this) stores address of node to be moved (other)
          other_before->next_=index;//in (other), removes the node with the value
          temp->next_ = p_head_old_;//closes the loop
          p_head_old_=nullptr;
          num_move++;
        }
      }
    }
    return num_move;
  }
}

// // Set operations (Automatic Assigment)
Set &Set::operator|=( Set const &other ) {// union
  if (other.p_head_==p_head_) return *this;//if you call it on itself
  //whatever that is in other that isnt in this is copied into this 
  Node *ptr {other.p_head_};
  if (ptr==nullptr) return *this;//if other is empty
  for (; ptr->next_!=nullptr; ptr=ptr->next_) {//does not deal with last node
    insert (ptr->value_);
  }
  insert (ptr->value_);//deals with last node
  return *this;
}

Set &Set::operator&=( Set const &other ) { // intersection
  //erases everything in (this) that isnt in other
  if (other.p_head_==p_head_) return *this; //do nothign if you call it on itself
  Node *ptr {p_head_};
  if (ptr==nullptr) return *this;//if (this) is empty do nothing
  while (ptr->next_!=nullptr) {//doesn't deal with the last node
    Node *temp {ptr};//stores the value of the ptr
    ptr=ptr->next_;//increments this first so you dont delete the pointer we're working with
    if (other.find (temp->value_)==nullptr) {//if the value in (this) is not in (other)
      erase (temp->value_);
    }
  }
  //deals with the last node
  if (other.find (ptr->value_)==nullptr) erase (ptr->value_);
  return *this;
}

Set &Set::operator^=( Set const &other ){ // symmetric difference
  //only keeps the ones that are unique to both
  if (other.p_head_==p_head_) {//if you call it on itself, it becomes empty
    clear ();
    return *this;
  }
  if (other.empty ()==true) return *this;
  Node *ptr {other.p_head_};
  for (; ptr->next_!=nullptr; ptr=ptr->next_) {//does not deal with last node
    if (find (ptr->value_)!=nullptr) {//if the value is in both sets
      erase (ptr->value_);
    } else {
      insert (ptr->value_);
    }
  }
  //deals with last node
  if (find (ptr->value_)!=nullptr) {//if the value is in both sets
      erase (ptr->value_);
    } else {
      insert (ptr->value_);
    }
  return *this;
}

Set &Set::operator-=( Set const &other ) { // minus
  //erases all the nodes in (other) that are in (this)
  if (other.p_head_==p_head_) {//if you call it on itself
    clear ();
    return *this;
  }
  if (other.empty()==true) return *this;
  Node *ptr {other.p_head_};
  for (; ptr->next_!=nullptr; ptr=ptr->next_) {//does not deal with last node
    if (find (ptr->value_)!=nullptr) {//if the node in (other) is in (this)
      erase (ptr->value_);
    }
  }
  //deals with last node
  if (find (ptr->value_)!=nullptr) {//if the node in (other) is in (this)
    erase (ptr->value_);
  }
  return *this;
}

// // Set operations (Binary)
Set Set::operator|( Set const &other ) const { // union
  Set temp {*this};//create copy
  temp|=other;
  return temp;
}
Set Set::operator&( Set const &other ) const { // intersection
  Set temp {*this};//creat copy
  temp&=other;
  return temp;
}
Set Set::operator^( Set const &other ) const { // symmetric difference
  Set temp {*this};//copy
  temp^=other;
  return temp;
}
Set Set::operator-( Set const &other ) const { // minus
  Set temp {*this};//create copy
  temp-=other;
  return temp;
}

//bool operators
// Returns 'true' if 'this' set is a superset of 'other' set; that is,
// all entries in the 'other' set are also in this set.
bool Set::operator>=( Set const &other ) const {//superset
  if (other.p_head_==p_head_) return true;//if you call it on itself
  if (other.size()==0 && size ()==0) return true;//if both are empty, true
  if (other.size()==0 && size ()!=0) return true;
  if (other.size ()!=0 && size()==0) return false;
  Node *ptr{other.p_head_};
  for (; ptr->next_!=nullptr; ptr=ptr->next_) {//doesnt deal with the last node
    if (find (ptr->value_)==nullptr) return false;//if you dont find it return false
  }
  if (find (ptr->value_)==nullptr) return false;//deals with last node
  return true;
}

// // A superset but not equal to.
bool Set::operator>( Set const &other ) const {
  //if other is a subset and they are not equal
  if (*this>=other && other.size()!=size ()) return true;
  else return false;
}
// // Is 'this' a subset of the other set?
bool Set::operator<=( Set const &other ) const {
  return other>=*this;
}
// // A subset but not equal to.
bool Set::operator<( Set const &other ) const {
  return other>*this;
}
bool Set::operator==( Set const &other ) const {
  if (other>=*this && *this>=other) return true;
  else return false;
}
bool Set::operator!=( Set const &other ) const {
  return !(*this==other);
}

Node *Set::head () {
  return p_head_;
}

///////////////////////////////////////////////////project work node////////////////////////////////////////////////////////////////////////////
Node::Node (int new_value, Node *new_next_) {
  value_=new_value;
  next_=new_next_;
}

int Node::value () const {
  return value_;
}

Node *Node::next () const{
  return next_;
}
///////////////////////////////////////////////////////////////////////////////////////////////////////

int main() {
  return 0;
}