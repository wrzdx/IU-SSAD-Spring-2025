#include <assert.h>
#include <iostream>
#include <type_traits>
#include <vector>

#include <algorithm> // For transform
#include <cctype> // For tolower
#include <string>

using namespace std;

/**
 * @class Person
 * @brief Abstract base class representing a person with a first name and last
 * Maintains a static count of all personnel instances.
 */
class Person {
protected:
    string fname; ///< First name of the person.
    string lname; ///< Last name of the person.

public:
    static int count; ///< Static counter for total number of Person instances,
                      ///< initialized to 0.

    /**
     * @brief Constructs a Person object with the given first and last names.
     * Increments the static count of personnel.
     * @param firstName The first name of the person.
     * @param lastName The last name of the person.
     */
    Person(const string &firstName, const string &lastName) :
        fname(firstName), lname(lastName) {
        count++;
    }

    /**
     * @brief Pure virtual function to generate an email address for the person.
     * @return string The email address in a format specific to the derived
     * class.
     */
    virtual string getEmail() const = 0;

    /**
     * @brief Virtual destructor to ensure proper cleanup in polymorphic
     * hierarchies.
     */
    virtual ~Person() = default;

    // Prevent copying to ensure unique instances and avoid memory issues
    Person(const Person &) =
            delete; ///< Deleted copy constructor to prevent copying.
    Person &operator=(const Person &) =
            delete; ///< Deleted assignment operator to prevent copying.
};

int Person::count = 0; // Initialize static member

/**
 * @class Student
 * @brief Represents a student, inheriting virtually from Person.
 * Generates student-specific email addresses.
 */
class Student : virtual public Person {
public:
    /**
     * @brief Constructs a Student object with the given first and last names.
     * @param firstName The first name of the student.
     * @param lastName The last name of the student.
     */
    Student(const string &firstName, const string &lastName) :
        Person(firstName, lastName) {}

    /**
     * @brief Generates a student email in the format
     * 'fname[0].lname@students.org' in lowercase.
     * @return string The generated email address.
     */
    string getEmail() const override {
        string firstPart = string(
                1,
                tolower(fname[0])); // First letter of first name in lowercase
        string secondPart = lname; // Copy of last name
        ranges::transform(secondPart, secondPart.begin(),
                          ::tolower); // Convert entire last name to lowercase
        string email = firstPart + "." + secondPart +
                       "@students.org"; // Assemble email
        return email;
    }

    /**
     * @brief Virtual destructor to ensure proper cleanup in polymorphic
     * hierarchies. Default implementation provided for safety.
     */
    virtual ~Student() = default;
};

/**
 * @class Employee
 * @brief Represents an employee, inheriting virtually from Person.
 * Generates employee-specific email addresses.
 */
class Employee : virtual public Person {
public:
    /**
     * @brief Constructs an Employee object with the given first and last names.
     * @param firstName The first name of the employee.
     * @param lastName The last name of the employee.
     */
    Employee(const string &firstName, const string &lastName) :
        Person(firstName, lastName) {}

    /**
     * @brief Generates an employee email in the format
     * 'fname[0].lname@employees.org' in lowercase.
     * @return string The generated email address.
     */
    string getEmail() const override {
        string firstPart = string(
                1,
                tolower(fname[0])); // First letter of first name in lowercase
        string secondPart = lname; // Copy of last name
        ranges::transform(secondPart, secondPart.begin(),
                          ::tolower); // Convert entire last name to lowercase
        string email = firstPart + "." + secondPart +
                       "@employees.org"; // Assemble email
        return email;
    }

    /**
     * @brief Virtual destructor to ensure proper cleanup in polymorphic
     * hierarchies.
     */
    virtual ~Employee() = default;
};

/**
 * @class TA
 * @brief Represents a Teaching Assistant, inheriting from both Student and
 * Employee. Uses employee email format as specified.
 */
class TA : public Student, public Employee {
public:
    /**
     * @brief Constructs a TA object with the given first and last names.
     * @param firstName The first name of the TA.
     * @param lastName The last name of the TA.
     */
    TA(const string &firstName, const string &lastName) :
        Person(firstName, lastName), Student(firstName, lastName),
        Employee(firstName, lastName) {}

    /**
     * @brief Generates a TA email in the format 'fname[0].lname@employees.org'
     * in lowercase.
     * @return string The generated email address.
     */
    string getEmail() const override {
        string firstPart = string(
                1,
                tolower(fname[0])); // First letter of first name in lowercase
        string secondPart = lname; // Copy of last name
        ranges::transform(secondPart, secondPart.begin(),
                          ::tolower); // Convert entire last name to lowercase
        string email = firstPart + "." + secondPart +
                       "@employees.org"; // Assemble email
        return email;
    }

    /**
     * @brief Virtual destructor to ensure proper cleanup in polymorphic
     * hierarchies.
     */
    virtual ~TA() = default;
};

int main() {
    static_assert(is_abstract_v<Person>);
    static_assert(is_base_of_v<Person, Employee>);
    static_assert(is_base_of_v<Person, Student>);
    static_assert(is_base_of_v<Person, TA>);
    static_assert(is_base_of_v<Employee, TA>);
    static_assert(is_base_of_v<Student, TA>);
    static_assert(is_polymorphic_v<Student>);
    static_assert(is_polymorphic_v<Employee>);
    static_assert(is_polymorphic_v<TA>);
    static_assert(!is_copy_constructible_v<Person>);
    static_assert(has_virtual_destructor_v<Person>);

    string fname, lname;

    cin >> fname >> lname;
    Student *s = new Student(fname, lname);
    assert(Person::count == 1);

    cin >> fname >> lname;
    Employee *e = new Employee(fname, lname);
    assert(Person::count == 2);

    cin >> fname >> lname;
    TA *t = new TA(fname, lname);
    assert(Person::count == 3);

    vector<Person *> people = {s, e, t};
    for (auto &p: people) {
        cout << p->getEmail() << endl;
        delete p;
    }
    return 0;
}
