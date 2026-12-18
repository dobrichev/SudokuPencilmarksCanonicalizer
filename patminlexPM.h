#include <stdio.h>
#include <set>
#include <string>
#include <cstring>
#include <algorithm>

namespace patminlex {
#include "t_128.h"

/*
 * Structure for storing and manipulating array of 9 128-bit fields.
 *
 * Used either for allowed digits on each position + flags for solved houses in solver,
 * or for forbidden cell values.
 */
struct pencilmarks {
	bm128 pm[9];
	static const pencilmarks xMask81;
	void clear() {
		for(int d = 0; d < 9; d++) {
			pm[d].clear();
		}
	}
	const bm128& operator[](int digit) const {
		return pm[digit];
	}
	bm128& operator[](int digit) {
		return pm[digit];
	}
	bool operator <(const pencilmarks& other) const {
		for(int d = 0; d < 9; d++) {
			//if(pm[d] < other[d]) return true;
			//if(!(pm[d] == other[d])) return false;
			int diff = pm[d].lge(other[d]);
			if(diff) return diff < 0;
		}
		return false;
	}
    void fromList(const char *src) {
    	clear();
    	std::string s(src);
    	std::size_t pos;
    	while(!s.empty()) {
    		const int i {std::stoi(s, &pos)};
    		if(!pos) break;
    		s = s.substr(pos);
    		if(i < 0 || i > 728) continue;
    		pm[i % 9].setBit(i / 9);
    	}
    }
    bool fromChars729(const char *src) {
    	clear();
    	const char* s = src;
		for(int c = 0; c < 81; c++) {
			for(int d = 0; d < 9; d++) {
				if(*s == '.' || *s == '0') pm[d].setBit(c);
				else if(*s != d + '1') return false;
				s++;
			}
		}
    	return true;
    }
    void toChars729(char* dest) const {
    	char* res = dest;
		for(int c = 0; c < 81; c++) {
			for(int d = 0; d < 9; d++) {
				*res = (char)(pm[d].isBitSet(c) ? '.' : d + '1');
				res++;
			}
		}
    }
};

struct bestTripletPermutation {
	int bestResult; //three bit best allowed composition for the givens within a triplet
	int resultMask; //6-bits mask of permutation indexes with 1 for the allowed permutations and zero otherwise
	int resultNumBits; //number of the possible permutations in the result mask
};

class patminlexPM {
	struct gridPattern {
		int rows[9]; // bitmask with non-empty cells within this row. Leftmost column is bit 8, rightmost column is bit 0.
		int digits[9][9]; // bitmask of "givens" ("restrictions") within the cell. Bit 0 is set if digit 1 is forbidden, etc.
		int numDigits[9][9]; // number of "givens" ("restrictions") in the cell. Cells with less restrictions are placed to the left.
		void setNumDigits() {
			for(int r = 0; r < 9; r++) {
				for(int c = 0; c < 9; c++) {
					numDigits[r][c] = _popcnt32(digits[r][c]);
				}
			}
		}
		void debug_print() const {
			printf("gridPattern\n");
			for(int r = 0; r < 9; r++) {
				for(int i = 0; i < 9; i++) {
					printf("%d", (rows[r] >> (8 - i)) & 1);
				}
				printf("\n");
				for(int i = 0; i < 9; i++) {
					printf("%d", numDigits[r][i]);
				}
				printf("\n");
			}
		}
	};

	//CAND_LIST_SIZE worst case is 15552 = 2 (transpose) * 6 (band permutations) * 6*6*6 (rows in a band perm) * 6 (stack perm)
	#define CAND_LIST_SIZE 15552

	struct candidate {
		char isTransposed;		//0=original source, 1=transposed source
		char mapRowsForward[9]; //source row N goes to target row mapRowsForward[N]
		char mapRowsBackward[9]; //target row M comes from source row mapRowsBackward[M]
		char stacksPerm;
		unsigned char colsPermMask[3];	//bitmask of size 6 with still allowed permutations that don't affect the upper part of the result

		static const int perm[6][3];	//all 6 possible mappings for 3 values. Used for stacks and columns within a stack reordering by a given permutation index[0..5]
		static const candidate defaultCandidate;

		void init(int transpose, int topRow) {
			*this = defaultCandidate;
			isTransposed = transpose;
			mapRowsForward[topRow] = 0;
			mapRowsBackward[0] = topRow;
		}
		void expandStacks(const gridPattern * const pair, int topKey, candidate *results, int &nResults);
	};
	struct mapper {
		//the map is composed for transformation of the canonicalized sub-grid to the original one, so that
		//originalGrid[i] = label[canonicalGrid[cell[i]]]
		char cell[81]={};
		char label[10]={};
		inline bool operator< (const mapper& rhs) const {
			return std::memcmp(this, &rhs, sizeof(mapper)) < 0;
		}
		void debug_print() const {
			for(int c = 0; c < 81; c++) {
				printf("%2.2d ", cell[c]);
			}
			printf("  ");
			for(int i = 0; i < 10; i++) {
				printf("%1.1d", label[i]);
			}
			printf("\n");
		}
	};

	static const int minCanNineBits[512]; //a precomputed minlexed recomposition of the bit triplets for any 9-bits input

	class mappers : public std::set<mapper> {};
	mappers theMaps;

	int fromString(const pencilmarks& source, gridPattern& normal, gridPattern& transposed);
	static int bestTopRowScore(gridPattern &p);
	void map(const char* src, char* results) const; //map back in all possible ways
	int size() const; //the number of automorphs = the number of ways an input can be mapped to the same output and vice versa
public:
	patminlexPM(const pencilmarks& source, pencilmarks& result, bool mapAwareness = false); //canonicalize & collect maps
};
} //namespace patminlex
