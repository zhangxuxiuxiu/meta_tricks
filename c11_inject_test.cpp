#include <iostream>
#include <memory>

class Valuer{
public:
	virtual size_t Value() = 0;
	virtual ~Valuer(){};
}; 

template<class T>
class ValueHolder : public Valuer{
public:
	virtual size_t Value() {
		return 99;
	};

	~ValueHolder(){}
};

template<template<class T, T> class Meta, class T, T Val>
class ValueHolder<Meta<T,Val>> : public Valuer{
public:
	virtual size_t Value() {
		return Val;
	};

	~ValueHolder(){}
};

template<>
class ValueHolder<std::string> : public Valuer{
public:
	virtual size_t Value() {
		return 88;
	};

	~ValueHolder(){}
};

template<class T>
struct Key{
	friend std::unique_ptr<Valuer> ValueOf(Key);
};

template<class K, class V>
struct Injector{
	friend std::unique_ptr<Valuer> ValueOf(Key<K>){
		return std::unique_ptr<Valuer>(new ValueHolder<V>());
	}
};

struct Tag1{};
struct Tag2{};
struct Tag3{};

int main(){
	sizeof(Injector<Tag1,int>) + sizeof(Injector<Tag2,std::integral_constant<size_t,20>>);
	sizeof(Injector<Tag3,std::string>);

	std::unique_ptr<Valuer> v1 =  ValueOf(Key<Tag1>());
	std::unique_ptr<Valuer> v2 =  ValueOf(Key<Tag2>());
	std::unique_ptr<Valuer> v3 =  ValueOf(Key<Tag3>());
	std::cout << "v1:" << v1->Value() << ",\tv2:" << v2->Value() << ",\tv3:" << v3->Value()<< '\n'; 
	return 0;
}

