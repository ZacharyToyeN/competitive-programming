# https://www.kaggle.com/competitions/titanic/overview
import sklearn as sk
from sklearn import model_selection as skmodel
from sklearn.linear_model import LogisticRegression, SGDRegressor
from sklearn.tree import DecisionTreeClassifier
from sklearn.neighbors import KNeighborsClassifier
from sklearn.discriminant_analysis import LinearDiscriminantAnalysis, QuadraticDiscriminantAnalysis
from sklearn.naive_bayes import GaussianNB, MultinomialNB, ComplementNB, BernoulliNB
from sklearn.svm import SVC
from sklearn.ensemble import RandomForestClassifier, AdaBoostClassifier, GradientBoostingClassifier
from sklearn.neural_network import MLPClassifier
import sklearn.metrics as skMet
from sklearn.utils.multiclass import type_of_target

# import numpy as np
import pandas as pd
# import scipy as scipy



file = '/workspaces/104638755/python_projects/ml/titanticTrain.csv'
dataset = pd.read_csv(file) # Creates dataframe
# Set all values to numbers so that it can be processed
dataset.loc[dataset['Sex'] == 'male', 'Sex'] = 0 # set all places in 'sex' column that are 'male' to 0
dataset.loc[dataset['Sex'] != 0, 'Sex'] = 1 # everything else to 1 (female)
dataset.drop(dataset[dataset.Age == 'NaN'].index,inplace=True) # Wtf is the NaN doing there
dataset.dropna(axis='rows',subset="Age",inplace=True)
# print(dataset['Age'] == 'NaN')
print(dataset)
# print(dataset.loc[888,['Age']])
# print(dataset[dataset.Age == 'NaN'].index)
x = dataset[["Pclass",'Sex','Age','SibSp','Parch','Fare']] # Colmns that taking values from
print(x)
x.head()
y = dataset.values[:,1]
y = [str(i) for i in y] # Convert to string
models = []
models.append(('LR', LogisticRegression(solver='liblinear', multi_class='ovr')))
models.append(('LDA', LinearDiscriminantAnalysis()))
models.append(('QDA', QuadraticDiscriminantAnalysis())) # Best model besides RFC
models.append(('KNN', KNeighborsClassifier()))
models.append(('CART', DecisionTreeClassifier()))
models.append(('DTSE', DecisionTreeClassifier(criterion = 'entropy')))
models.append(('GNB', GaussianNB()))
models.append(('MNB', MultinomialNB()))
models.append(('CNB',ComplementNB()))
models.append(('BNB',BernoulliNB()))
models.append(('SVM', SVC(gamma='auto')))
models.append(('SVR', SVC(kernel = 'rbf', random_state = 0)))
models.append(('RFC',RandomForestClassifier(criterion='gini'))) # Takes longer if max_depth isn't set
models.append(('ADA',AdaBoostClassifier()))
models.append(('GBC',GradientBoostingClassifier())) # New best
models.append(('MLP',MLPClassifier(max_iter=2000))) # Nerual network

print("Model\t\tAccuracy\tStandard deviation")
for name, model in models:
    kfold = skmodel.StratifiedKFold(n_splits=10, random_state=1, shuffle=True)
    cv_results = skmodel.cross_val_score(model, x, y, cv=kfold, scoring='accuracy')
    print(f"{name}\t\t{round(cv_results.mean(), 2)}\t\t{round(cv_results.std(), 2)}")