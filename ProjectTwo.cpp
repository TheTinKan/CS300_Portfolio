#include <iostream>
#include <cctype>
#include <fstream>
#include <algorithm>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct Course {
	string courseNum;
	string courseTitle;
	vector<string> prereqs;
};

struct Node {
	Course course;
	Node* left = nullptr;
	Node* right = nullptr;

	Node(const Course& newCourse) : course(newCourse) {}
};

class BinarySearchTree {
private:
	Node* root = nullptr;

	void printInOrder(Node* node) const {
		if (node == nullptr) {
			return;
		}

		printInOrder(node->left);

		cout << node->course.courseNum << ", "
			<< node->course.courseTitle << endl;

		printInOrder(node->right);
	}

	void deleteTree(Node* node) {
		if (node == nullptr) {
			return;
		}

		deleteTree(node->left);
		deleteTree(node->right);
		delete node;
	}

public:
	BinarySearchTree() = default;

	~BinarySearchTree() {
		deleteTree(root);
	}

	BinarySearchTree(const BinarySearchTree&) = delete;
	BinarySearchTree& operator=(const BinarySearchTree&) = delete;

	bool insert(const Course& course)
	{
		Node** current = &root;

		while (*current != nullptr) {
			if (course.courseNum < (*current)->course.courseNum) {
				current = &((*current)->left);
			}
			else if (course.courseNum > (*current)->course.courseNum) {
				current = &((*current)->right);
			}
			else {
				return false;
			}
		}

		*current = new Node(course);
		return true;
	}

	const Course* search(const string& courseNum) const
	{
		Node* current = root;

		while (current != nullptr) {
			if (courseNum == current->course.courseNum) {
				return &(current->course);
			}
			else if (courseNum < current->course.courseNum) {
				current = current->left;
			}
			else {
				current = current->right;

			}
		}
		return nullptr;
	}

	void printCourseList() const {
		printInOrder(root);
	}

	void swapWith(BinarySearchTree& other) {
		swap(root, other.root);
	}
};

	string trim(const string& value) {
		const string whitespace = " \t\n\r\f\v";
		size_t start = value.find_first_not_of(whitespace);

		if (start == string::npos) {
			return "";
		}

		size_t end = value.find_last_not_of(whitespace);
		return value.substr(start, end - start + 1);
	}

	string toUpper(string value) {
		transform(value.begin(), value.end(), value.begin(),
			[](unsigned char c) { return toupper(c); });

		return value;
	}

	vector<string> splitCSVLine(const string& line) {
		vector<string> fields;
		string field;
		stringstream ss(line);

		while (getline(ss, field, ',')) {
			fields.push_back(trim(field));
		}

		if (!line.empty() && line.back() == ',') {
			fields.push_back("");
		}

		return fields;
	}

	bool loadCourses(const string& fileName, BinarySearchTree& courseTree) {
		ifstream iFile(fileName);

		if (!iFile.is_open()) {
			cerr << "Error: Could not open file " << fileName << endl;
			return false;
		}

		vector<Course> courses;
		string line;
		int lineNumber = 0;

		while (getline(iFile, line)) {
			lineNumber++;

			vector<string> fields = splitCSVLine(line);

			if (fields.size() < 2 || fields[0].empty() || fields[1].empty()) {
				cout << "Error: Invalid course data on line " << lineNumber << endl;
				return false;
			}

			while (fields.size() > 2 && fields.back().empty()) {
				fields.pop_back();
			}

			Course course;
			course.courseNum = toUpper(fields[0]);
			course.courseTitle = fields[1];

			for (size_t i = 2; i < fields.size(); ++i) {
				if (fields[i].empty()) {
					cout << "Error: Empty prerequisite on line " << lineNumber << endl;
					return false;
				}

				course.prereqs.push_back(toUpper(fields[i]));
			}

			courses.push_back(course);
		}

		iFile.close();

		if (courses.empty()) {
			cout << "Error: Course file is empty " << fileName << endl;
			return false;
		}

		BinarySearchTree tempTree;

		for (const Course& course : courses) {
			if (!tempTree.insert(course)) {
				cout << "Error: Duplicate course number " << course.courseNum << endl;
				return false;
			}
		}

		for (const Course& course : courses) {
			for (const string& prereq : course.prereqs) {
				if (tempTree.search(prereq) == nullptr) {
					cout << "Error: Prerequisite " << prereq
						<< " for course " << course.courseNum
						<< " was not found." << endl;
					return false;
				}
			}
		}


		courseTree.swapWith(tempTree);

		cout << "Course data loaded successfully!" << endl;
		cout << courses.size() << " courses loaded." << endl;

		return true;
	}

	void printCourse(const BinarySearchTree& courseTree, string courseNum) {
		courseNum = toUpper(trim(courseNum));

		const Course* course = courseTree.search(courseNum);

		if (course == nullptr) {
			cout << "Course " << courseNum << " not found." << endl;
			return;
		};

		cout << course->courseNum << ", "
			<< course->courseTitle << endl;

		if (course->prereqs.empty()) {
			cout << "Prerequisites: None" << endl;
		}
		else {
			cout << "Prerequisites: ";

			for (size_t i = 0; i < course->prereqs.size(); ++i) {
				string prereqNum = course->prereqs[i];

				const Course* prereqCourse = courseTree.search(prereqNum);

				cout << prereqNum;

				if (prereqCourse != nullptr) {
					cout << " (" << prereqCourse->courseTitle << ")";
				}

				if (i < course->prereqs.size() - 1) {
					cout << ", ";
				}
			}
			cout << endl;
		}
	}


int main() {
	BinarySearchTree courseTree;
	bool loaded = false;
	string choice;

	cout << "Welcome to the course planner." << endl;

	while (true) {
		cout << "\n1. Load Course Data Structure." << endl;
		cout << "2. Print Course List." << endl;
		cout << "3. Print Course" << endl;
		cout << "9. Exit" << endl;
		cout << "\nWhat would you like to do?";

		getline(cin, choice);
		choice = trim(choice);

		if (choice == "1") {
			string fileName;

			cout << "Enter the file name: ";
			getline(cin, fileName);
			
			fileName = trim(fileName);

			if (loadCourses(fileName, courseTree)) {
				loaded = true;
			}
		}
		else if (choice == "2") {
			if (!loaded) {
				cout << "Please load the course data first." << endl;
			}
			else {
				cout << "\nHere is a sample schedule:" << endl;
				courseTree.printCourseList();
			}
		}
		else if (choice == "3") {
			if (!loaded) {
				cout << "Please load the course data first." << endl;
			}
			else {
				string courseNum;

				cout << "What course do you want to know about? ";

				getline(cin, courseNum);
				printCourse(courseTree, courseNum);
			}
		}
		else if (choice == "9") {
			cout << "Exiting the program." << endl;
			break;
		}
		else {
			cout << "Invalid choice. Please try again." << endl;
		}

		if (cin.eof()) {
			break;
		}
	}

	return 0;
}