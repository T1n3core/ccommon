#CCOMMON - COMMON LANGUAGE FEATURES LIBRARY FOR C
Includes features such as error handling wrappers and generic common data structures.
*WIP*

##WORKING FEATURES

###OPTION 
A wrapper for possibly missing returns, located in option.h.
Works as a reminder to do a missing value check instead of returning null and forgetting a null check.

Usage:
- use DEFINE_OPTION(NAME, T) to define an option type, the type will be called option_NAME, T is the type you wish to wrap
- check if the value is present with the boolean option_NAME.is_present
- retrieve the value from option_NAME.value
- use the constructor macro OPTION_SOME(T, VALUE) to construct an option with a value
- use the constructor macro OPTION_NONE(T) to construct an option with no value

###RESULT
A wrapper for returns that might produce an error, located in result.h.
Contains either the value or an error.

Usage:
- use DEFINE_RESULT(NAME, V, E) to define a result type, the type will be called result_NAME, V is the value type, E is the error type
- use DEFINE_RESULT_VOID(NAME, E) to define a result with no value type, basically an option of an error
- check if the value is ok with the boolean result_NAME.is_ok
- retrieve the value with result_NAME.data.value
- retrieve the error value with result_NAME.data.error

###STACK

##WORK IN PROGRESS

Data structures:
- vector
- queue
- dequeue
- list
