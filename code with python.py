# n = 10
# y = 20
# print(n+y)
# n = int(input('Enter a number to get the table:'))
# for i in range(1, 11):
#     print(n, 'x', i, '=', n*i)

# name = str (input('Enter your name:'))
# for i in name:
#     print(name)


# n = int(input('Enter the number:'))
# for i in range(0, n, 2):
#     # print(n, '\n')
#     # print(range)
#     print(i)


# try:
#     odd = int(input('Enter the number:')) 

#     for i in range(1, odd, 2):
#         print(i)
# except:
#     print('Enter again correct integer datatype value.')

# ## the sum of the n number 

# try:
#     n = int(input('Enter the Number:'))
#     total = 0
#     for i in range(1, n+1):
#         total = total + n
#         print( 'Sum =',total)
# except:
#     print('Enter again correct integer datatype value.')

# for i in range(1, 21, 2):
#     print(i)

# try:
#     n1 = int(input('Enter the table no. '))
#     n2 = int(input('Enter the number as far as\n you with to take the Table:'))
#     for i in range(1, n2+1):
#         print(f'{n1} * {i} = {n1*i}')
# except:
#     print('Enter again correct integer datatype value.')

# try:
#     n = int(input('Enter the number to get the fictoiral:'))
#     fact = 1
#     for i in range(1,n+1):
#         fact = fact * i
#     print('Factorial is:', fact)
# except:
#     print('Enter again correct integer datatype value.')


# n = int(input('Enter the numbers for reversing:'))
# rev = 0
# while n>0 :
#     digit = n % 10
#     rev = rev * 10 + digit
#     n = n // 10
#     print(rev)
# print(f'Reverse is : {rev}')


# n = int(input('Enter the Numbers:'))
# count = 0
# while n > 0:
#     count = count + 1
#     n = n//10
#     print(count)
# print('The total numbers is: ',count)


# # Palindrome:

# try:
#     n = int(input('Enter the Numbers to \nFind it is Palindrome or not: '))
#     temp = n
#     rev = 0
#     while n>0:
#         digit = n % 10
#         rev = rev * 10 + digit
#         n =n //10
#         # print(rev)
#     if (temp == rev ):
#         print('Palindrome!')
#     else:
#         print('Not Palindrome!')

# except:
#     print('Enter again correct integer datatype value.')


# # Armstrong:
# try:
#     n = int(input('Enter the Number to find it is Armstrong:'))
#     temp = n
#     total = 0
#     while n>0:
#         digit = n %10
#         total = total + digit**3
#         n = n // 10
#     if (temp == total):
#         print('Armstrong!')
#     else:
#         print('Not Armstrong!')
# except:
#     print('Enter again correct integer datatype value.')

# def greet():
#     # print("Hi, this is the funtion.")
#     s = 10 
# # greet()
# print(greet())


# def greet(name):
#     # print("Faizan")
#     print("Hello", name)
# greet("Ali")
# greet("Faizan")

# def check():
#     try:
#         num = int(input("Enter the number to Check\n Is it even or odd:"))
#         if (num%2 == 0):
#             print("Even Number!")
#         else:
#             print("Odd Number!")
#     except:
#         print("Enter the correct (intger) Number!")
# check()

# def check_even_odd(n):
#     n = int(input("Enter the number"))
#     if n % 2 == 0:
#         return "Even"
#     else:
#         return "Odd"

# for i in range(1, 11):
#     print(i, check_even_odd(i))

# def check():
#     n = int(input("Enter the number"))
#     for i in range(1, n+1):
#         if(n%2 == 0):
#             print("Even!")
#         else:
#             print("Odd!")
# check()

# def grade():
#     try:
#         marks = float(input("Enter Your marks to find the Grades:"))

#         if marks>=90:
#             print("A+")
#             if(marks>=95):
#                 print("Excellent! with A+ Grade!")
#                 if(marks>=98):
#                     print("Extraordanary!")
#                     if(marks >= 100):
#                         print("Greatest Marks!")

#         elif marks>=80:
#             print("A")
#             if(marks>=85):
#                 print("Very Nice with A Grate!")

#                 if(marks>=88):
#                     print("Great!")

#         elif marks>=70:
#             print("B")
#             if(marks>=75):
#                 print("Nice You are Pass!")
#                 if(marks>=78):
#                     print("Nice!")

#         elif marks>=60:
#             print("C")
#             if(marks>=65):
#                 print("Pass!")
#                 if(marks>=68):
#                     print("Good!")

#         elif marks>= 50:
#             print("D")
#             if(marks>=55):
#                 print("Pass!")
#                 if(marks>=58):
#                     print("Good!")

#         elif marks>=40:
#             print("E")
#             if(marks>=45):
#                 print("Pass!")
#                 if(marks>=98):
#                     print("Ok Marks!")

#         elif (marks>33 and marks<=40):
#             print("E")
#             if marks>35:
#                 print("Just Ok!")
            
#         elif marks<=33:
#             print("Fail!")
        
#     except:
#         print("Enter the correct (Float or Interger) Marks!")

# grade()

# marks = float(input("Enter The Marks:"))
# temp = marks 
# def get_grade(marks):
#     if marks >= 90:
#         return "A+"
#     elif marks >= 80:
#         return "A"
#     elif marks >= 50:
#         return "Pass"
#     else:
#         return "Fail"

# for marks in [temp]:
#     print(marks, get_grade(marks))

# n = int(input("Enter Number:"))
# # temp = n
# def is_prime(n):
#     if n < 2:
#         return False
#     for i in range(2, n):
#         if n % i == 0:
#             return False
#     return True

# for i in range(1, 21):
#     if is_prime(i):
#         print(i, "is Prime Number! ")


# def calculate_grade(marks):

#     if marks >= 90:
#         return "A+"
#     elif marks >= 80:
#         return "A"
#     elif marks >= 70:
#         return "B"
#     elif marks >= 60:
#         return "C"
#     elif marks >= 50:
#         return "D"
#     else:
#         return "Fail"


# while True:

#     name = input("\nEnter student name (or exit): ")

#     if name.lower() == "exit":
#         break

#     marks = int(input("Enter marks: "))

#     if marks < 0 or marks > 100:
#         print("Invalid marks!")
#         continue

#     grade = calculate_grade(marks)

#     print("Student:", name)
#     print("Grade:", grade)


# def calculator(a, b, operator):

#     if operator == "+":
#         return a + b

#     elif operator == "-":
#         return a - b

#     elif operator == "*":
#         return a * b

#     elif operator == "/":

#         if b != 0:
#             return a / b
#         else:
#             return "Cannot divide by zero!"

#     else:
#         return "Invalid operator!"


# while True:

#     print("\n1. Addition")
#     print("2. Subtraction")
#     print("3. Multiplication")
#     print("4. Division")
#     print("5. Exit")

#     choice = input("Choose option: ")

#     if choice == "5":
#         print("Calculator Closed!")
#         break

#     if choice not in ["1", "2", "3", "4"]:
#         print("Invalid choice!")
#         continue

#     a = float(input("Enter first number: "))
#     b = float(input("Enter second number: "))

#     operators = {
#         "1": "+",
#         "2": "-",
#         "3": "*",
#         "4": "/"
#     }

#     result = calculator(a, b, operators[choice])

#     print("Result:", result)



# import random

# def guessing_game(secret, guess):

#     if guess < secret:
#         return "Too Low!"

#     elif guess > secret:
#         return "Too High!"

#     else:
#         return "Correct! You Won!"


# secret_number = random.randint(1, 50)
# attempts = 0

# while True:

#     guess = int(input("Guess a number (1-50): "))
#     attempts += 1

#     result = guessing_game(secret_number, guess)

#     print(result)

#     if guess == secret_number:
#         print("Attempts:", attempts)
#         break



# def calculate_bill(total):

#     if total >= 10000:
#         discount = total * 0.20

#     elif total >= 5000:
#         discount = total * 0.10

#     else:
#         discount = 0

#     return total - discount


# total = 0

# while True:

#     price = float(input("Enter product price (0 to finish): "))

#     if price == 0:
#         break

#     elif price < 0:
#         print("Invalid price!")
#         continue

#     total += price

# final_bill = calculate_bill(total)

# print("\nTotal:", total)
# print("Final Bill:", final_bill)
# print("You Saved:", total - final_bill)


# def calculate_salary(hours, rate):

#     if hours > 40:
#         overtime = hours - 40
#         salary = (40 * rate) + (overtime * rate * 1.5)

#     else:
#         salary = hours * rate

#     return salary


# while True:

#     name = input("\nEnter employee name (exit to stop): ")

#     if name.lower() == "exit":
#         break

#     hours = float(input("Enter working hours: "))
#     rate = float(input("Enter hourly rate: "))

#     if hours < 0 or rate < 0:
#         print("Invalid input!")
#         continue

#     salary = calculate_salary(hours, rate)

#     print("Employee:", name)
#     print("Salary:", salary)


# def check_answer(user_answer, correct_answer):

#     if user_answer.lower() == correct_answer.lower():
#         return 1
#     else:
#         return 0


# questions = [
#     ("What is the capital of Pakistan?", "Islamabad"),
#     ("Which language are we learning?", "Python"),
#     ("What is 5 + 5?", "10"),
#     ("Which keyword creates a function?", "def"),
#     ("What does CPU stand for?", "Central Processing Unit")
# ]

# score = 0

# for question, answer in questions:

#     print("\n", question)

#     user_answer = input("Your answer: ")

#     score += check_answer(user_answer, answer)

# print("\nFinal Score:", score, "/", len(questions))

# if score == 5:
#     print("Excellent!")
# elif score >= 3:
#     print("Good Job!")
# else:
#     print("Keep Practicing!")


# def library(books, choice, book_name):

#     if choice == "1":

#         if book_name in books:
#             books.remove(book_name)
#             return "Book Borrowed Successfully!"

#         else:
#             return "Book Not Available!"

#     elif choice == "2":

#         if book_name not in books:
#             books.append(book_name)
#             return "Book Returned Successfully!"

#         else:
#             return "Book Already Available!"


# books = ["Python", "C++", "Java", "AI"]

# while True:

#     print("\n--- LIBRARY SYSTEM ---")
#     print("1. Borrow Book")
#     print("2. Return Book")
#     print("3. View Books")
#     print("4. Exit")

#     choice = input("Choose option: ")

#     if choice == "4":
#         break

#     elif choice == "3":
#         print("Available Books:", books)
#         continue

#     elif choice not in ["1", "2"]:
#         print("Invalid Choice!")
#         continue

#     book_name = input("Enter book name: ")

#     message = library(books, choice, book_name)

#     print(message)


# def check_password(password):
#     n = input("Enter the Password:")
#     return password == n


# attempts = 3

# while attempts > 0:

#     password = input("Enter password: ")

#     if check_password(password):
#         print("Access Granted!")
#         break

#     else:
#         attempts -= 1
#         print("Wrong Password!")
#         print("Attempts Left:", attempts)

# if attempts == 0:
#     print("Account Locked!")


import secrets
import string


def generate_password(length: int) -> str:
    if length < 4:
        raise ValueError("Password length must be at least 4.")

    groups = [
        string.ascii_uppercase,
        string.ascii_lowercase,
        string.digits,
        "!@#$%^&*()-_=+",
    ]
    all_chars = "".join(groups)

    chars = [secrets.choice(group) for group in groups]
    chars += [secrets.choice(all_chars) for _ in range(length - len(groups))]
    secrets.SystemRandom().shuffle(chars)
    return "".join(chars)


def ask_length(min_len: int = 4, max_len: int = 64) -> int:
    while True:
        try:
            value = int(input(f"Password length ({min_len}-{max_len}): "))
            if min_len <= value <= max_len:
                return value
            print(f"Enter a number between {min_len} and {max_len}.")
        except ValueError:
            print("Please enter a whole number.")


def run_generator() -> None:
    length = ask_length()
    password = generate_password(length)
    print(f"Generated password: {password}")


if __name__ == "__main__":
    run_generator()
