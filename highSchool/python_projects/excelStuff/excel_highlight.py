# https://openpyxl.readthedocs.io/en/stable/pandas.html

# It's recommened to save a copy before putting it in to this

# df is the one with emails
# masterDf is the one that is modifyied
import openpyxl
from openpyxl.styles import Font, Color, colors, fills, PatternFill
from openpyxl.utils.dataframe import dataframe_to_rows
from IPython.display import display
import pandas as pd
import sys
  
# ==================================================
VERSION_CHECK = True
INFORMATION = False
LIST_OF_EMAILS_TO_HIGHLIGHT = "/workspaces/104638755/python_projects/excelStuff/pandas_openpyxl.xlsx"
MAIN_FILE = "/workspaces/104638755/python_projects/excelStuff/other_list.xlsx"
OUTPUT_FILE = "/workspaces/104638755/python_projects/excelStuff/other_list1.xlsx"
email_row = 0
email2_row = 2
HOW_FAR_TO_GO = 25
# =================================================


print("Starting. . .")

if VERSION_CHECK:
    print("Checking versions. . .")
    print(f"Python: {sys.version}")
    print(f"pandas: {pd.__version__}")
    print(f"openpyxl: {openpyxl.__version__}")


# Master list
masterDf = pd.DataFrame(pd.read_excel(LIST_OF_EMAILS_TO_HIGHLIGHT))
masterWb = openpyxl.load_workbook(LIST_OF_EMAILS_TO_HIGHLIGHT)
masterWs = masterWb.active
# Get main list
df = pd.DataFrame(pd.read_excel(MAIN_FILE))
wb = openpyxl.load_workbook(MAIN_FILE)
ws = wb.active

if (INFORMATION):
    print(masterDf.head())
    print(df.head())
    # display(df)

for cnt, row in enumerate(df.iterrows()): # Set row to one with emails
    if (df.iat[cnt, email_row] == df.iat[cnt, email2_row]):
        placement = str(chr(ord("A") + email2_row)) + str(cnt+2) # where it is in the file
        ws[placement] = "" # Delete it's contents
    for count, j in enumerate(masterDf.iterrows()): # For every email in the emails list
        if (df.iat[cnt, 0] == masterDf.iat[count, 0]):
            # placement = f"A{cnt+2}"
            # ws[placement].fill = PatternFill(start_color="FFFF00", end_color="FFFF00", fill_type = "solid")
            for k in range(0, HOW_FAR_TO_GO):
                placement = str(chr(ord("A") + k)) + str(cnt + 2)
                ws[placement].fill = PatternFill(start_color="FFFF00", end_color="FFFF00", fill_type = "solid")
            break

print("Finished")
wb.save(OUTPUT_FILE)
