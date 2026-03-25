import random
finallis=[]
lis=[]
while (len(finallis) < 50):  # implementing the loop until the size of list is 50
    while (len(lis)) <= 5:
        lis.append(random.uniform(.5, 1.5))  # getting a random set of weights for our model (values between 0.5 and 1.5)
    # print(lis)
    # print(lis)
    if lis not in finallis:
        finallis.append(lis)  # getting only the unique list of weights (avoiding duplicate weights)
    lis = []

# print(len(finallis))