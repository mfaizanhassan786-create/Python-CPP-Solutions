# Ask the user to enter their age in years. 
# Calculate and display their approximate age in months, weeks, days, 
# and hours using appropriate variables and arithmetic operators.
# 
# age_years = float(input("Enter your age in years: "))

# Calculate approximate age in months, weeks, days, and hours
# months = age_years * 12
# weeks = age_years * 52
# days = age_years * 365
# hours = days * 24

# Display the results
# print(f"Age in months: {months}")
# print(f"Age in weeks: {weeks}")
# print(f"Age in days: {days}")
# print(f"Age in hours: {hours}")

## Write a program to display your name, age, university, and department.

# print("Ali")
# print("18")
# print("Agriculture University of Faisalabad.")

## Take two numbers from the user and calculate their sum.

# n1 = float(input("Enter the First Number:"))
# n2 = float(input("Enter the Second Number:"))
# print(n1+n2)

## Take length and width from the user and calculate the area.

# len = float(input("Enter the Lenght for the Measure of Area: "))
# wid = float(input("Enter the width for the Measure of the Area: "))
# print(len+wid)

## Take an integer from the user and check whether it is even or odd.

# num = int(input("Enter a Number to find it is Even or ODD:"))
# if (num % 2 == 0):
    # print("Even")
# else:
    # print("ODD")

## Take two numbers from the user and display the largest number.

# n1 = float(input("Enter the first Number:"))
# n2 = float(input("Enter the Second Number:"))
# if(n1>n2):
    # print(f"{n1} is Large number.")
# elif (n1 == n2):
    # print("Both are equals.")
# else:
    # print(f"{n2} is Large number.")

## Take marks of five subjects, calculate total marks, obtained marks, and percentage.

# total = float(input("Enter your total Marks:"))
# for num in range (5):
#     x = float(input(f"Enter Your Subject{num}:"))
# sum = sum + x
# print(f"Total Obtained Marks is {sum}")
# total = float(input("Enter your total Marks:"))
# percentage = sum/total
# print(f"Your Percentage is {percentage}:")
# print("Thank You Very Much!")

num_subjects = 5
marks_per_subject = int(input("Enter Your Marks per Subject:"))
obtained_marks = 0.0

for i in range(1, num_subjects + 1):
    score = float(input(f"Enter marks for Subject {i} (out of {marks_per_subject}): "))
    obtained_marks += score

total_marks = num_subjects * marks_per_subject
percentage = (obtained_marks / total_marks) * 100

print(f"\nTotal Marks: {total_marks}")
print(f"Obtained Marks: {obtained_marks}")
print(f"Percentage: {percentage:.2f}%")
