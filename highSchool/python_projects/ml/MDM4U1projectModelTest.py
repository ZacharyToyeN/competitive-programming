# Requirements:
# pip install scikit-learn
# pip install pandas
# pip install python3
def warn(*args, **kwargs):
    pass
import warnings
warnings.warn = warn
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

import pandas as pd

file = '/workspaces/104638755/python_projects/ml/MDM4U1project.csv'
dataset = pd.read_csv(file) # Creates dataframe
# Set all values to numbers so that it can be processed
x = dataset.values[1:,1:]
y = dataset.values[1:,0]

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
    kfold = skmodel.StratifiedKFold(n_splits=3, random_state=1, shuffle=True)
    cv_results = skmodel.cross_val_score(model, x, y, cv=kfold, scoring='accuracy')
    print(f"{name}\t\t{round(cv_results.mean(), 2)}\t\t{round(cv_results.std(), 2)}")
# Warnings can be ignored because data set is too small