//https://ledas.com/post/857-how-to-hack-c-with-templates-and-friends/
//https://github.com/dfrib/accessprivate
//https://dfrib.github.io/a-foliage-of-folly/
//https://accu.org/journals/overload/28/156/harrison%5F2776/

#pragma once

#include<type_traits> //remove_pointer_t, integral_constant
#include<functional> //mem_fn

namespace smp{
	template<class Tag>
	struct Tagger{
		template<class Value>
		struct ValueHolder{
			friend auto TagValue(Tagger*){
				return static_cast<Value*>(nullptr);
			}
		};
		// declare here so that it can be argument(ie Tagger) looked up
		friend auto TagValue(Tagger*);
	};

	template<class Tag>
	using TaggedValue = std::remove_pointer_t< decltype( TagValue(static_cast<Tagger<Tag>*>(nullptr)) ) >; 
}

// why ... here => b' following 'std::integral_constant<decltype(Val), Val>' will be treated as two macro arguments b' of ','
#define SMP_TAG_VALUE(Tag, ...)	template struct smp::Tagger<Tag>::ValueHolder<__VA_ARGS__>;	

#define DEFINE_PRIVATE_MEMBER(Tag, Val)	SMP_TAG_VALUE(Tag, std::integral_constant<decltype(Val), Val>);	

namespace access{
	template<class Tag>
	auto MemFn(){
		return std::mem_fn( smp::TaggedValue<Tag>::value );
	}
}

