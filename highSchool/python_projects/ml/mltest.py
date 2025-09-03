    # Time to dip a foot into machine learning
# Lets see how this goes
# Iris data set
# --------------
# Try to determinate what kind of iris a flower is based on a Data Set of Characteristics

import sklearn as sk
from sklearn import model_selection as skmodel
from sklearn.linear_model import LogisticRegression
from sklearn.tree import DecisionTreeClassifier
from sklearn.neighbors import KNeighborsClassifier
from sklearn.discriminant_analysis import LinearDiscriminantAnalysis
from sklearn.naive_bayes import GaussianNB
from sklearn.svm import SVC
import sklearn.metrics as skMet

import numpy as np
import pandas as pd
from pandas.plotting import scatter_matrix
from matplotlib import pyplot as plt
import matplotlib as mpl
import scipy as scipy

# Settings
DATA_SUMMUARY = False
DATA_VISUALIZATION = False # doesn't work in vscode
VERSION_CHECK = False

# Check the versions of libraries
# Python version
import sys

if VERSION_CHECK:
    print("Checking versions. . .")
    print('Python: {}'.format(sys.version))
    print('scipy: {}'.format(scipy.__version__))
    print('numpy: {}'.format(np.__version__))
    print('matplotlib: {}'.format(mpl.__version__))
    print('pandas: {}'.format(pd.__version__))
    print('sklearn: {}'.format(sk.__version__))

# Load dataset
url = "https://raw.githubusercontent.com/jbrownlee/Datasets/master/iris.csv"
names = ['sepal-length', 'sepal-width', 'petal-length', 'petal-width', 'class']
# pd.read_csv can acess data from a CSV files in the form of a data frame.
# names=names, add titles to each column.
dataset = pd.read_csv(url, names=names)
if DATA_SUMMUARY:
    # Data summary.
    # dataset.head(N) Prints the first N rows of the dataset including titles if names=names
    print(dataset.head(20))

    # dataset.describe() Statictics of each attribute, as percentiles
    print(dataset.describe())

    # class distribution, how many of each class are there? and the dtype: how big the memory block is for the data frame??
    print(dataset.groupby('class').size())

    print()


# Data visualization with pyplot and matplotlib
if DATA_VISUALIZATION:
    # Showing a histogram using .hist() horizational bar chart
    dataset.hist()
    plt.show()

    # pd.scatter_matrix(DATA FRAME) shows a scatter plot matrix of the data frame
    # "A scatter matrix (pairs plot) compactly plots all the numeric variables we have in a dataset against each other one." pandas documentation
    scatter_matrix(dataset)
    plt.show()

# Data
x = dataset.values[:,0:4]
# Answers
y = dataset.values[:,4]

# Split arrays or matrices into random train and test subsets.
# Quick utility that wraps input validation, next(ShuffleSplit(). split(X, y)),
# and application to input data into a single call for splitting (and optionally subsampling) data into a one-liner.
X_train, X_validation, Y_train, Y_validation = skmodel.train_test_split(x, y, test_size=0.20, random_state=1)

"""
Testing
--- Simple Linear algorithms ---
Logistic Regression (LR)
Linear Discriminant Analysis (LDA)

--- Nonelinear algorithms ---
K-Nearest Neighbors (KNN).
Classification and Regression Trees (CART).
Gaussian Naive Bayes (NB).
Support Vector Machines (SVM).
"""

# Different ML models
models = []
models.append(('LR', LogisticRegression(solver='liblinear', multi_class='ovr')))
models.append(('LDA', LinearDiscriminantAnalysis()))
models.append(('KNN', KNeighborsClassifier()))
models.append(('CART', DecisionTreeClassifier()))
models.append(('NB', GaussianNB()))
models.append(('SVM', SVC(gamma='auto')))

# evaluate models
for name, model in models:
    # .StratifiedKFold() Provides train/test indices to split data in train/test sets.
    kfold = skmodel.StratifiedKFold(n_splits=10, random_state=1, shuffle=True)

    cv_results = skmodel.cross_val_score(model, X_train, Y_train, cv=kfold, scoring='accuracy')
    # Mean it how accuracte it was, .std() is the standard deviation, how tight is it? Spread wide or close.
    print(name, round(cv_results.mean(), 2), round(cv_results.std(), 2))

# SVM is the best closely followed by LDA


# Predictions
bestModel = SVC(gamma='auto')
bestModel.fit(X_train, Y_train)
# Tries to predict on the test data set
predictions = bestModel.predict(X_validation)

# Shows how accuracte it was
print(round(skMet.accuracy_score(Y_validation, predictions), 5))
# Shows errors?
print(skMet.confusion_matrix(Y_validation, predictions))
# A full report
print(skMet.classification_report(Y_validation, predictions))