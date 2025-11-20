#include <utility>
#include <type_traits>
#include <iostream>
#include <cassert>

#include "private_access_v3.h"

// access private members
class Private {
	private:
		int data, data2;
		char str;

		int sum() const{
			return data + data2;
		}

		int minus(int base) const{
			return base + data - data2;
		}
	public:
		Private(): data(12),data2(23),str('c'){} 
};

struct TagSum{};
struct TagMinus{};
struct TagData{};

DEFINE_PRIVATE_MEMBER(TagData, &Private::data);
DEFINE_PRIVATE_MEMBER(TagSum, &Private::sum);
DEFINE_PRIVATE_MEMBER(TagMinus, &Private::minus);


typedef int (Private::*sumFn)() const;


int main(){
	Private obj;

	assert( 35 == access::MemFn<TagSum>()(obj));
	assert( -1 == access::MemFn<TagMinus>()(obj, 10));
	assert( 12 == access::MemFn<TagData>()(obj));	
	access::MemFn<TagData>()(obj) = 99;	
	assert( 99 == access::MemFn<TagData>()(obj));	
	
	return 0;
}

