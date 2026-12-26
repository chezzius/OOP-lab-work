CXX = g++

CXXFLAGS = -std=c++17 -Wall -Wextra

TARGET = game
SRCS = main.cpp \
       Robot.cpp Position.cpp \
       Cell.cpp GameField.cpp Factory.cpp \
       Renderers/GameRenderer.cpp Renderers/FileVisualization.cpp \
       Abilities/Healing.cpp \
       Abilities/HitAround.cpp \
       Abilities/LongDistanceHit.cpp \
       Abilities/Teleportation.cpp \
       Statuses/Burning.cpp \
       Statuses/Overload.cpp \
       Statuses/Shield.cpp \
       Statuses/Slow.cpp \
       Levels/Level.cpp Levels/RandomLevelGenerator.cpp Levels/InfiniteLevelProducer.cpp Levels/FileLevelProducer.cpp \
       Inputer/InputHandler.cpp Menus/PauseMenu.cpp App/App.cpp \
       Savings/SaveManager.cpp Savings/SavedGame.cpp

OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: all clean