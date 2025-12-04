#pragma once
#include<string>
using namespace std;
class Person
{
private:
	string p_name;
	int p_age;
public:
	Person(): p_name(" "), p_age(0) {}
	Person(const string& name, int age) : p_name(name), p_age(age) {}

	const string& getName() { return p_name; }
	int getAge() { return p_age; }

	void setName(const string& u_name) {
		p_name = u_name;
	}
	void setAge(int u_age) {
		p_age = u_age;
	}

};

