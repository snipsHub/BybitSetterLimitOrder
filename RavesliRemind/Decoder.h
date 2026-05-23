#ifndef CLS
#define CLS 
#include <iostream>
#include <memory>
#include <unordered_map>

template<class T>
class MyCls
{
private:
	//std::unique_ptr<T> unPtr;
	std::unordered_map<int, T> mymap;
	int RefCounter = 0;
public:
	MyCls(std::unordered_map<int,T>& myMap , const int Counter):mymap(myMap),RefCounter(Counter) {}
	MyCls operator=(const MyCls& param);
	~MyCls() {};
};










#endif // !CLS
