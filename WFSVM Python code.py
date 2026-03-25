import pandas as pd
import numpy as np
import random
from operator import add, sub
import tryme

def cleanme(df1):  # creating a function that will remove the unwanted columns (columns with strings)
    df1 = df1.dropna()
    df1.drop(['no'], axis=1, inplace=True)
    return df1

def weightassign(weights, df2):  # assigning the weights for each column
    trainme = []
    df3 = df2.sample(frac=0.8)  # contains a random 80% sample of the dataset
    x = df3.values  # this will be the table value
    y = df3['y'].values  # this will be the test data
    x1 = np.delete(x, 6, axis=1)
    for i in x1:
        dummy = []
        for lis1, lis2 in zip(i, weights):
            dummy.append(lis1 * lis2)  # weighing the different features (multiplying the feature value with weight)
        trainme.append(dummy)  # final training data
    return trainme, y

def algorithmtest(weights, df2):  # used for implementing the algorithm
    temp = 1
    options = (add, sub)  # storing add and subtract functions to randomly add or subtract
    score = 0
    lisme = []
    from sklearn.model_selection import train_test_split
    trainme, y = weightassign(weights, df2)
    from sklearn.svm import SVC
    # from sklearn.ensemble import RandomForestClassifier
    while (temp < 51):  # assigning the weights to the train data
        # trainme, y = weightassign(weights, df2)
        X_train, X_test, y_train, y_test = train_test_split(trainme, y, test_size=0.2,random_state=1)  # implementing the sampling
        # importing the support vector machines
        clf = SVC(kernel='rbf')  # we are using a linear kernel
        clf.fit(X_test, y_test)
        finscore = clf.score(X_test, y_test)  # predicting and storing the score of our model to the variable
        learnrate = 0.001  # going to change our weights by a factor of 0.001
        if score < finscore:
            score = finscore
            lisme = weights
        operation = random.choice(options)
        weights = [operation(z, learnrate) for z in weights]  # randomly adding or subtracting the data
        temp += 1
    return score, lisme  # returning the best score and corresponding weights


if __name__ == '__main__':
    finalweight = 0
    finalscore = 0
    myscore = 0
    myweight = 0
    dfweightlis=[]
    dfscorelis=[]
    df = pd.read_csv('hybrid_data.csv')  # loading the dataset
    maindf = cleanme(df)  # implementing the dataset preparation
    # print(maindf.columns)
    for i in range(len(tryme.finallis)):
        print(i)
        temp = 0
        while (temp < 50):
            traindata, y = weightassign(tryme.finallis[i], maindf)  # dataset preparation
            score, weight = algorithmtest(tryme.finallis[i], maindf)  # applying the algorithm
            if myscore < score:
                myscore = score
                myweight = weight
            temp += 1
        print(myscore)
        print(myweight)
        print('-'*300)
        dfscorelis.append(myscore)
        dfweightlis.append(myweight)
        if finalscore < myscore:
            finalweight = myweight
            finalscore = myscore
        myscore=0
        myweight=[]
    print(finalscore)
    print(finalweight)
    table=pd.DataFrame()
    table['scores']=dfscorelis
    table['weights']=dfweightlis
    table.to_csv('pairs.csv')