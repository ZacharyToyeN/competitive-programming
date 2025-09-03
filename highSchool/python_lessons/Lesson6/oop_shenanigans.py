class Food:
    def __init__(self, taste_score, name):
        self.taste = taste_score
        self.name = name



    def describe_food(self):
        if self.taste > 8:
            flavour_description = "delicious"
        elif self.taste >= 5:
            flavour_description = "meh"
        else:
            flavour_description = "gross"
        print(f"{self.name} is a {flavour_description} dish")


if __name__ == "__main__":
    kebab = Food(9, "kebab")
    sandwich = Food(5, "sandwich")
    caviar = Food(2, "caviar")


    kebab.describe_food()
    sandwich.describe_food()
    Food.describe_food(sandwich)

