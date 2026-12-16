/**
* @file ProjectTwo.cpp
* @brief Advising Assistance Program for ABC University
* Uses a Binary Search Tree to store and retrieve computer science course information.
* 
* @author:	Austin Phillips
* @course:	CS 300
* @date:	December 10, 2026
*/

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <sstream>
#include <limits>

using namespace std;

// ======================
// Course Structure
// ======================
// Holds all information for a single course
struct Course {
	string courseNumber;				// Unique course identifier
	string courseName;					// Full title of the course
	vector<string> prerequisites;		// List of prerequisite course numbers
};

// ========================
// Binary Search Tree Node
// ========================
// Internal node used by the Binary Search Tree
struct Node {
	Course course;
	Node* left;
	Node* right;

	Node(Course aCourse) {
		course = aCourse;
		left = nullptr;
		right = nullptr;
	}
};

// ==========================
// Binary Search Tree Class
// ==========================
class BinarySearchTree {
private:
	Node* root;

	void addNode(Node* node, Course course);
	void inOrder(Node* node);
	Node* search(Node* node, string courseNumber);

public:
	BinarySearchTree();
	void Insert(Course course);
	void PrintCourseList();
	void PrintCourse(string courseNumber);
	Course Search(string courseNumber);
};

// Constructor
BinarySearchTree::BinarySearchTree() {
	root = nullptr;
}

// Public Insert
void BinarySearchTree::Insert(Course course) {
	if (root == nullptr) {
		root = new Node(course);
	}
	else {
		addNode(root, course);
	}
}

// Private recursive insert
void BinarySearchTree::addNode(Node* node, Course course) {
	if (course.courseNumber < node->course.courseNumber) {
		if (node->left == nullptr) {
			node->left = new Node(course);
		}
		else {
			addNode(node->left, course);
		}
	}
	else {
		if (node->right == nullptr) {
			node->right = new Node(course);
		}
		else {
			addNode(node->right, course);
		}
	}
}

// Public print all courses in-order
void BinarySearchTree::PrintCourseList() {
	inOrder(root);
}

// Private in-order traversal
void BinarySearchTree::inOrder(Node* node) {
	if (node != nullptr) {
		inOrder(node->left);
		cout << node->course.courseNumber << ", " << node->course.courseName << endl;
		inOrder(node->right);
	}
}

// ==========================
// Private recursive search
// ==========================
Node* BinarySearchTree::search(Node* node, string courseNumber) {
	if (node == nullptr) {
		return nullptr;
	}

	if (node->course.courseNumber == courseNumber) {
		return node;
	}

	if (courseNumber < node->course.courseNumber) {
		return search(node->left, courseNumber);
	}

	return search(node->right, courseNumber);
}

//
// Public search
//
Course BinarySearchTree::Search(string courseNumber) {

	Course emptyCourse;

	// Convert input to uppercase for case-insensitive searches
	transform(courseNumber.begin(), courseNumber.end(), courseNumber.begin(), ::toupper);

	Node* result = search(root, courseNumber);

	if (result != nullptr) {
		return result->course;
	}

	return emptyCourse;
}

// =========================================
// Print a single course and prerequisites
// =========================================
void BinarySearchTree::PrintCourse(string courseNumber) {

	Course course = Search(courseNumber);

	if (course.courseNumber.empty()) {
		cout << "Course " << courseNumber << " was not found." << endl;
		return;
	}

	// Print the requested course
	cout << course.courseNumber << ", " << course.courseName << endl;

	// Print prerequisites with both number and title
	if (!course.prerequisites.empty()) {
		cout << "Prerequisites: ";
		for (size_t i = 0; i < course.prerequisites.size(); ++i) {
			Course prereqCourse = Search(course.prerequisites[i]);

			if (!prereqCourse.courseNumber.empty()) {
				cout << prereqCourse.courseNumber << ", " << prereqCourse.courseName;
			}
			else {
				// Fallback if somehow the prerequisite is missing
				cout << course.prerequisites[i];
			}

			if (i < course.prerequisites.size() - 1) {
				cout << "; ";
			}
		}
		cout << endl;
	}
	else {
		cout << "Prerequisites: None" << endl;
	}
}

// ======================
// Function Prototypes
// ======================

void loadCourses(string filename, BinarySearchTree& bst);
void displayMenu();

// ===============
// Main Function
// ===============
// Main program loop. continues until user chooses to exit
int main() {
	BinarySearchTree bst;
	int choice = 0;
	string filename;
	string courseNumber;

	cout << "Welcome to the course planner." << endl;

	while (choice != 9) {
		displayMenu();

		// Check if input is not an integer
		if (!(cin >> choice)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize> ::max(), '\n');
			cout << "Invalid input. Please enter a number." << endl << endl;
			continue;
		}

		switch (choice) {
		case 1:
			// Load courses from a user specified CSV file
			cout << "Enter the file name: ";
			cin.ignore();
			getline(cin, filename);

			cout << "File entered: " << filename << endl;

			loadCourses(filename, bst);
			break;

		case 2:
			// Print all courses in alphanumeric order
			cout << "Here is a sample schedule:" << endl << endl;
			bst.PrintCourseList();
			cout << endl;
			break;

		case 3:
			// Look up and display a single course
			cout << "What course do you want to know about? ";
			cin >> courseNumber;
			transform(courseNumber.begin(), courseNumber.end(), courseNumber.begin(), ::toupper);

			bst.PrintCourse(courseNumber);

			cout << endl;

			break;

		case 9:
			cout << "Thank you for using the course planner!" << endl;
			break;

		default:
			cout << choice << " is not a valid option." << endl;
			break;
		}
	}

	return 0;
}

// ======================
// Display Menu
// ======================
void displayMenu() {
	cout << "1. Load Data Structure." << endl;
	cout << "2. Print Course List." << endl;
	cout << "3. Print Course." << endl;
	cout << "9. Exit" << endl;
	cout << endl;
	cout << "What would you like to do? ";
}

// =============================
// Load Courses from CSV file
// =============================
void loadCourses(string filename, BinarySearchTree& bst) {
	ifstream file(filename);
	
	if (!file.is_open()) {
		cout << "Error: Unable to open file." << filename << endl;
		return;
	}

	vector<string> allCourseNumbers;
	string line;


	// First pass: collect course numbers
	while (getline(file, line)) {
		if (line.empty()) continue;

		stringstream ss(line);
		string token;
		vector<string> tokens;

		while (getline(ss, token, ',')) {
			tokens.push_back(token);
		}

		if (tokens.size() < 2) {
			cout << "Error: Line has fewer than 2 fileds." << endl;
			file.close();
			return;
		}

		allCourseNumbers.push_back(tokens[0]);
	}

	// Reset file to beginning
	file.clear();
	file.seekg(0);

	// Second pass: create course objects
	int count = 0;

	while (getline(file, line)) {
		if (line.empty()) continue;

		stringstream ss(line);
		string token;
		vector<string> tokens;

		while (getline(ss, token, ',')) {
			tokens.push_back(token);
		}

		Course course;
		course.courseNumber = tokens[0];
		course.courseName = tokens[1];

		// Add prerequisites
		for (size_t i = 2; i < tokens.size(); ++i) {
			if (tokens[i].empty()) continue;

			// Validate that the prerequisite exists
			bool found = false;
			for (const string& existing : allCourseNumbers) {
				if (existing == tokens[i]) {
					found = true;
					break;
				}
			}

			if (!found) {

				cout << "Error: Prerequisite " << tokens[i] << " does not exist in the file." << endl;
				file.close();
				return;
			}

			course.prerequisites.push_back(tokens[i]);
		}

		bst.Insert(course);
		count++;
	}

	file.close();
	cout << count << " courses loaded successfully." << endl;
}