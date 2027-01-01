#Compilateur
CXX = g++

#Options de compilation
CXXFLAGS = -Wall -Wextra -std=c++17

#Exécutable
TARGET = programme

#Répertoires
SRC_DIR = src
OBJ_DIR = obj
INC_DIR = include

#Options include
INC = -I$(INC_DIR)

#Fichiers Objets
OBJ = $(OBJ_DIR)/Personnage.o \
	$(OBJ_DIR)/Jauge.o \
	$(OBJ_DIR)/Monstres.o \
	$(OBJ_DIR)/Objet.o \
	$(OBJ_DIR)/Position.o \
	$(OBJ_DIR)/Donjon.o \
	$(OBJ_DIR)/Game.o \
	$(OBJ_DIR)/Affichage.o \
	$(OBJ_DIR)/main.o

#Régle principale
all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) $(INC) -o $@ $^

#Compilation fichiers
$(OBJ_DIR)/Personnage.o: $(SRC_DIR)/Personnage.cpp $(INC_DIR)/Personnage.hpp
	$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@

$(OBJ_DIR)/Jauge.o: $(SRC_DIR)/Jauge.cpp $(INC_DIR)/Jauge.hpp
	$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@

$(OBJ_DIR)/Monstres.o: $(SRC_DIR)/Monstres.cpp $(INC_DIR)/Monstres.hpp
	$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@

$(OBJ_DIR)/Objet.o: $(SRC_DIR)/Objet.cpp $(INC_DIR)/Objet.hpp
	$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@

$(OBJ_DIR)/Position.o: $(SRC_DIR)/Position.cpp $(INC_DIR)/Position.hpp
	$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@

$(OBJ_DIR)/Donjon.o: $(SRC_DIR)/Donjon.cpp $(INC_DIR)/Donjon.hpp
	$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@

$(OBJ_DIR)/Game.o: $(SRC_DIR)/Game.cpp $(INC_DIR)/Game.hpp
	$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@

$(OBJ_DIR)/Affichage.o: $(SRC_DIR)/Affichage.cpp $(INC_DIR)/Affichage.hpp
	$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@

$(OBJ_DIR)/main.o: $(SRC_DIR)/main.cpp
	$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@

#Nettoyage des fichiers
clean:
	rm -f $(OBJ) $(TARGET)

re: clean all