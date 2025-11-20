//https://ledas.com/post/857-how-to-hack-c-with-templates-and-friends/
//http://bloglitb.blogspot.com/2010/07/access-to-private-members-thats-easy.html
//https://gist.github.com/altamic/d3778f906b63c6983ef074635eb36c85
//https://github.com/dfrib/accessprivate

#pragma once

#include <tuple>
#include <functional>
#include <utility> //forward
#include <type_traits> //integral_constant

#include "injector.h"


#define DECLARE_PRIVATE_MEMBER(Tag, memPtr) 				\
template struct injector::Inject<Tag, std::integral_constant<decltype(memPtr),memPtr>>;

namespace access{
	template<class Tag>
	auto MemFn(){
		auto memPtr = injector::StateOf<Tag>::value;
		return std::mem_fn(memPtr);
	}

// access private fields
#if __cplusplus >= 201703L
	template<class Host, auto... memPtrs>
	struct Fields{
		friend auto unpack_host(typename injector::Inject<Host, Fields>::type*, Host& obj ){ 
			return std::forward_as_tuple(obj.*memPtrs...); 
		}
	};
#else
	template<class MemPtr, MemPtr... memPtrs>
	struct SubFields {
		template<class Host>
		friend auto eval_fields(SubFields*, Host& obj){
			return std::forward_as_tuple(obj.*memPtrs...); 
		}
	};

	template<class Host, class... SubFieldDefines>
	struct Fields {
		friend auto unpack_host(typename injector::Inject<Host, Fields>::type*, Host& obj){ 
			return std::tuple_cat( eval_fields(static_cast<SubFieldDefines* >(nullptr), obj)... ); 
		}
	};
#endif

	// why injector::StateOf<Host>*=Fields* here?
	// b' unpack_host can only be name lookuped through Fields
	template<class Host>
	auto Unpack(Host& obj){
		return unpack_host(static_cast<injector::StateOf<Host>*>(nullptr), obj);
	}

}
