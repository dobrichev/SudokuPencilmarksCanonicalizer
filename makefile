#gnu compiler
GCXX = g++ 

FILELIST = patminlexPM.cpp
TARGET = patminlexPM

TEST_FILELIST = test.cpp
TEST_TARGET = test

all:
	@echo 'Building target $(TARGET) using g++'
	$(GCXX) -fvisibility=hidden -funsafe-loop-optimizations -pedantic -flto -O3 -march=native -Wall -fpic -shared -o $(TARGET).so $(FILELIST)
	@echo 'Building target $(TEST_TARGET) using g++'
	$(GCXX) -pedantic -flto -O3 -march=native -Wall $(TEST_FILELIST) -o $(TEST_TARGET) -ldl
	@echo 'Done'

clean:
	rm -f *.o
