## variables:

# x = 1
# y = 2
# #String:

# print(x ,"and", y)
# msg  = """ I am a student and I am 
# learn the python and I am the student of the 
# AI """

# #Output:

# print(msg)
# #len() Function:

# print(len(msg))

## Indexing:
## Code with Example:
# print(msg[0:10])
# print(msg[10:-1])

## Escape Sequance:
 
# course = "Python \"is  Pragraming"
# print(course)
# next = "Python \\ is  Pragraming"
# print(next)

# #f-String:
# name = "Ali"
# age = 20

# print(f"My name is {name} and I am {age} years old.")

## String Methods:

# line = "Python is the Programming language."
# print(line.upper())
# print(line.lower())
# print(line.title())
# print(line.rstrip())
# print(line.lstrip())
# print(line.find("Pro"))
# print(line.replace("the", "a"))
# print("Pro" in line)
# print("Swift" in line )

# # Numbers and Operators:

# a = 12
# b = 1.2
# c = 3 + 4j
# print(c) 
## + - / * ** // % etc

## Searching on the google for the math functions.

## Type Conversion:

# x = input("x : ")
# y = int(x) + 1
# print(f"x: {x}, y : {y}")

# int(x)
# float(x)
# bool(x)
# str(x)

## Comparison Operators:
# ------------------

## Conditional Statements:

# temp = float(input("Enter the Temperature:"))

# if temp > 30 :
#     print("It's Warm")
#     print("Drink the water")
# elif temp > 20:
#     print("Its a nice day.")
# else:
#     print("Its cold.")
# print("Done!")

 
 ## Ternary Operator:

# age = int(input("Enter your age:"))
# msg = "Eligible!" if age >= 18 else "Not Eligible!"
# print(msg)

## Logical Operator:

## or and not 

## Chaining Comparison operator:

# age = 22
# if 18 <= age <= 60:
#     print("Eligible!")

## Loops:

# for Numbers in range(1, 10, 2):
#     print("Attempt",  Numbers ,Numbers * "." )

## For.. else:

# successful = True  
# for Numbers in range(3):
#     print("Attempt")
#     if successful:
#         print("Successful")
#         break
#     else:
#         print("Attempted 3 times and failed.")

## Nested loop:

# for x in range(5):
#     for y in range(3):
#         print(f"({x},{y})")


# for x in range(5):
#     print(type(x))

## Iterables:
# for x in "Python":
#     print(x)

# for y in [1, 2, 3, 4, 5]:
    # print(y)

## While Loop:

# num = 100
# while num > 0:
#     print(num)
#     num //= 2

# cmd = None ## cmd = ""
# while cmd != "quite":
#     cmd = input(">")
#     print("ECHO ", cmd)


## Functions:

# def greet(first_name, last_name):
#     print(f"Hi! {first_name} {last_name}")
#     print("Welcome to here!")
# greet("Faizan", "Hassan")

## Types of Functions:

## 1. Perform a task
## 2. Return a value


# def get_greeing(name):
#     return f"Hi {name}"

# msg = get_greeing("Faizan")
# file = open("conter.txt", "w")
# file.write(msg)
# print(msg)
# print()
# print(file)

# def mul(*Numbers):
#     print(Numbers)
# mul(2, 3, 4, 5)

# def add(a,b):
#     return a+b

# print(add(2,3))