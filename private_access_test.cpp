#include <iostream>
#include <cassert>

#include "private_access.h"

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
};

struct TagSum{};
struct TagMinus{};
struct TagField{};

namespace access{ // required by clang that explicit instantiation must be in ns 
#if __cplusplus >= 201703L
	template struct Fields<Private,&Private::data, &Private::str, &Private::data2>;
#else 
	template struct Fields<Private,SubFields<decltype(&Private::data), &Private::data>, SubFields<decltype(&Private::str), &Private::str>, SubFields<decltype(&Private::data2), &Private::data2>>;
#endif
}

template struct injector::Inject<TagField, std::integral_constant<decltype(&Private::data),&Private::data>>;
template struct injector::Inject<TagSum, std::integral_constant<decltype(&Private::sum),&Private::sum>>;
template struct injector::Inject<TagMinus, std::integral_constant<decltype(&Private::minus),&Private::minus>>;

typedef int (Private::*sumFn)() const;


int main(){
	Private obj;

	auto dup = access::Unpack(obj);
	auto tpl = std::make_tuple(12, 'c', 23);
	dup = tpl; 
	assert( tpl == access::Unpack(obj) );
	std::cout << std::get<0>(dup) << '\t' << std::get<1>(dup) << '\t' << std::get<2>(dup) << '\n';

	assert( 35 == access::MemFn<TagSum>()(obj));
	assert( -1 == access::MemFn<TagMinus>()(obj, 10));
	assert( 12 == access::MemFn<TagField>()(obj));	
	access::MemFn<TagField>()(obj) = 99;	
	assert( 99 == access::MemFn<TagField>()(obj));	
	
	return 0;
}
