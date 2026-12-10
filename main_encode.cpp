#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <dirent.h>
#include "constants.h"
#include <cmath>
#include <vector>
#include <bitset>

#define ROUNDNUM(x) ((int)(x + 0.5f))
#define TSGD(E) ((E <= 0) ? E = -2 * E : E = E * 2 - 1)

using namespace std;

////////////////////////////////
const uint8_t limit = 64;
uint64_t byteCount, buff;
uint16_t totalSize;
char* bufferOut;
////////////////////////////////

void findAndReplaceAll(string& data, string toSearch, string replaceStr) {
	// Get the first occurrence
	size_t pos = data.find(toSearch);
	// Repeat till end is reached
	while( pos != std::string::npos)
	{
		// Replace this occurrence of Sub String
		data.replace(pos, toSearch.size(), replaceStr);
		// Get the next occurrence from the current position
		pos =data.find(toSearch, pos + replaceStr.size());
	}
}

/*
static inline dynamic_bitset<> golombRice(uint32_t x, uint16_t k) { // starts 0, 1, 2 ...
// Inverse Unary coding: 1, 01, 001, 0001...
	int m = 1 << k;
	int q = x / m;
	int size = q + 1 + k;
	dynamic_bitset<> code (size);

	size--;
	for (int i = 0; i < q; ++i) size--;
	code[size] = 1;

	for (int j = k - 1; j >= 0; j--) {
		size--;
		code[size] = (x >> j) & 1;
	}

	return code;
}
*/

static inline string golombRice(uint32_t x, uint16_t k) { // starts 0, 1, 2 ...
// Inverse Unary coding: 1, 01, 001, 0001...
	int m = 1 << k;
	int q = x / m;
	int size = q + 1 + k;
	string code;
	code.resize(size);
	int pos = 0;

	for (int i = 0; i < q; ++i) { code[pos++] = '0'; }

	code[pos++] = '1';

	for (int j = k - 1; j >= 0; j--) {
		if ( ((x >> j) & 1) == 0) code[pos++] = '0';
		else code[pos++] = '1';
	}

	return code;
}

/*
static inline int golombRiceSize(uint32_t x, uint16_t k) { // starts 0, 1, 2 ...
	int m = 1 << k;
	int q = x / m;
//	int size = q + 1 + k;
	return q + 1 + k;
}
*/

/*
static inline int golombRiceValue(uint32_t x, uint16_t k) { // starts 0, 1, 2 ...

	string code;
	code.resize(k+1);
	int pos = 0;

	code[pos++] = '1';

	for (int j = k - 1; j >= 0; j--) {
		if ( ((x >> j) & 1) == 0) code[pos++] = '0';
		else code[pos++] = '1';
	}

	return stoi(code, 0, 2);
}
*/

static inline void process(uint64_t value, uint64_t bitSize) {
	uint64_t leftBitsCount, rightBitsCount, leftValue, x = 1;

	uint16_t _totalSize = totalSize;

	_totalSize += bitSize;
	if (_totalSize < limit) { // put bits
		buff = buff << bitSize;
		buff += value;
	}
	else { // write bits
		rightBitsCount = _totalSize - limit;
		leftBitsCount = bitSize - rightBitsCount;
		leftValue = value >> rightBitsCount;

		buff = buff << leftBitsCount;
		buff += leftValue;

		_totalSize = rightBitsCount;
		uint64_t _byteCount = byteCount;

		bufferOut[_byteCount++] = (buff >> 56) & 0xFF;
		bufferOut[_byteCount++] = (buff >> 48) & 0xFF;
		bufferOut[_byteCount++] = (buff >> 40) & 0xFF;
		bufferOut[_byteCount++] = (buff >> 32) & 0xFF;
		bufferOut[_byteCount++] = (buff >> 24) & 0xFF;
		bufferOut[_byteCount++] = (buff >> 16) & 0xFF;
		bufferOut[_byteCount++] = (buff >>  8) & 0xFF;
		bufferOut[_byteCount++] = (buff      ) & 0xFF;

		byteCount = _byteCount;
//		cout << buff << " ";

		buff = ( (x << rightBitsCount) - 1) & (value); // (((1 << k) - 1) & (number >> (p - 1)))
	}
	totalSize = _totalSize;
}

static inline void blocking(int E, int K) {
	string bits = golombRice(E, K);
	int size = bits.size();
	int blockCount = ceil(size / (float)limit);
	int residual = size % limit;
	string subBits;

	uint64_t val = 0;
	int start = 0;

//	cout << "blocking" << E << " " << K << " " << bits << " " << size << " " << blockCount << " " << endl;

	for (int i = 0; i < blockCount - 1; i++) {
		subBits = bits.substr(start, limit); //	cout << subBits << endl;
		start += limit;

		for (int j = 0; j < limit; j++) {
			val += ( bits[limit - 1 - j] - '0' ) * (1 << j);
		}
//		cout << val << endl;
		process(val, limit);
	}

	val = 0;
	subBits = bits.substr(start, residual);
	for (int j = 0; j < residual; j++) {
		val += ( subBits[residual - 1 - j] - '0' ) * (1 << j);
	}
	process(val, residual);
}

/*
static inline void TSGD(int16_t& E)
{
	if (E <= 0) E = -2 * E;
	else E = E * 2 - 1;
}
*/

static inline uint16_t LOG(uint16_t avg)
{
	if (avg < 2) return 0;
	else if (avg < 4) return 1;
	else if (avg < 8) return 2;
	else if (avg < 16) return 3;
	else if (avg < 32) return 4;
	else if (avg < 64) return 5;
	else if (avg < 128) return 6;
	else if (avg < 256) return 7;
	else if (avg < 512) return 8;
	else if (avg < 1024) return 9;
	else return 10;
}

int main(int argc, char** argv)
{
	clock_t startTime = clock();
	double time;
/*
	if (argc != 4) { cout << "Please use \"halic_encoder.exe input output -type\" format!" << endl; return 0; }
    string input = argv[1], output = argv[2], fileType = argv[3];

		if (fileType == "-gdc") {
			findAndReplaceAll(input, "\\", "/");
			findAndReplaceAll(output, "\\", "/");
			//output.append(".gdc");

			ifstream fileIn(input, ios::in | ios::binary | ios::ate);
			if (!fileIn.is_open()) { cout << "File not read" << endl; return 0; }

			uint32_t size = fileIn.tellg();
			fileIn.seekg(0, ios::beg);
			char* bufferIn = new char[size];
			fileIn.read(bufferIn, size);
			fileIn.close();

			char* header = new char[3];
			header[0] = 71; header[1] = 68; header[2] = 67;

			ofstream fileOut(output, ios::out | ios::binary);
			fileOut.write(header, 3);
			fileOut.write(bufferIn, size);
			delete[] bufferIn;
			fileOut.close();

			return 0;
		}
*/

	vector <string> fileInputList, fileOutputList;
	bool fileOrDirectory = false; // file:true, directory:false

	string input, output;
	input = output = "C:/Qt/Qt Projects/TEST_IMAGES/images40";
//	input = output = "C:/Users/Hakan/source/repos/ConsoleApplication1/images40";
//	input = output = "C:/Users/Hakan/source/repos/ConsoleApplication1/bmpToPnmNew";

	string extension = input.substr(input.size() - 4, 4);
	if (extension == ".pnm" /*|| extension == ".ppm"*/) fileOrDirectory = true; // file

		findAndReplaceAll(input, "\\", "/");
		findAndReplaceAll(output, "\\", "/");

		if (fileOrDirectory) {
			//cout << "File Compression " << input << " " << output << endl;
			fileInputList.push_back(input);
			fileOutputList.push_back(output);
		}
		else {
			if (input.at(input.size() - 1) != '/') input.push_back('/');
			if (output.at(output.size() - 1) != '/') output.push_back('/');
			//cout << "Directory Compression " << input << " " << output << endl;
			DIR* directory = opendir(input.c_str());
			struct dirent* entry;

			while ((entry = readdir(directory)) != NULL) {
				//if (entry->d_name[0] == '.') continue;
				string name = entry->d_name;
				if (name.size() > 4) {
					name = name.substr(name.size() - 4, 4);
					//cout << name << " ";
					if (name == ".pnm"/* || name == ".ppm"*/) {
						fileInputList.push_back(input + entry->d_name);
						fileOutputList.push_back(output + entry->d_name + ".halic");
					}
				}
			}
			closedir(directory);
		}

		/////////////////////////////////////////////////////////

	uint64_t generalTotalSize = 0;

	for (uint16_t k = 0; k < fileInputList.size(); k++) {

		buff = 0;
		totalSize = 0;
		byteCount = 5; // 0,1,2,3 -> 4 byte for width and height

		string path = fileInputList.at(k);
		cout << path << endl;

		/////////////////////////////////////////////////////////
		ifstream fileIn(path, ios::in | ios::binary | ios::ate);
		if (!fileIn.is_open()) { cout << "File not read" << endl; return 0; }

		uint32_t size = fileIn.tellg();
		fileIn.seekg(0, ios::beg);

		char headerTemp[20];
		fileIn.read(headerTemp, 20);
		string header = headerTemp;
		//cout << header;

		int pos = 3, length;
		length = header.find('\n', pos);
		length -= pos;
		header = header.substr(pos, length);
		//cout << header << endl;

		string widthStr = header.substr(0, header.find(' '));
		string heightStr = header.substr(header.find(' ') + 1);

		uint16_t headerSize = widthStr.size() + heightStr.size() + 9;

		int width = stoi(widthStr);
		int height = stoi(heightStr);
		if (width > 65535 || height > 65535) { cout << "Image width or height cannot be greater than 65535 px!"; return 0; }
		//cout << width << "_" << height << "_" << headerSize;

		size -= headerSize;
		fileIn.seekg(headerSize, ios::beg);
		char* bufferIn = new char[size];
		fileIn.read(bufferIn, size);
		fileIn.close();

		/////////////////////////////////////////////////////////
		// Allocate 2-d arrays
		int16_t** Y = new int16_t* [height];
		for (int i = 0; i < height; ++i) Y[i] = new int16_t[width];

		int16_t** U = new int16_t* [height];
		for (int i = 0; i < height; ++i) U[i] = new int16_t[width];

		int16_t** V = new int16_t* [height];
		for (int i = 0; i < height; ++i) V[i] = new int16_t[width];

		int16_t** E_Y = new int16_t*[height];
		for(int i = 0; i < height; ++i) E_Y[i] = new int16_t[width];

		int16_t** E_U = new int16_t*[height];
		for(int i = 0; i < height; ++i) E_U[i] = new int16_t[width];

		int16_t** E_V = new int16_t*[height];
		for(int i = 0; i < height; ++i) E_V[i] = new int16_t[width];

		/////////////////////////////////////////////////////////
		uint8_t R, G, B;
		uint32_t counter;

/*
		vector<bool> RVectorBool(256, 0);
		vector<bool> GVectorBool(256, 0);
		vector<bool> BVectorBool(256, 0);

		for (int i = 0; i < height; i++) {
			for (int j = 0; j < width; j++) {
				R = bufferIn[counter++];
				G = bufferIn[counter++];
				B = bufferIn[counter++];
				RVectorBool[R] = 1; GVectorBool[G] = 1; BVectorBool[B] = 1;
			}
		}
		/////////////////////////////////////////////////////////
		/////////////////////////////////////////////////////////
		vector<uint8_t> RVector;
		vector<uint8_t> GVector;
		vector<uint8_t> BVector;

		for (int i = 0; i < 256; i++) {
			if (RVectorBool.at(i)) RVector.push_back(i);
			if (GVectorBool.at(i)) GVector.push_back(i);
			if (BVectorBool.at(i)) BVector.push_back(i);
		}
		//for (int i = 0; i < RVector.size(); i++) cout << i << "_" << RVector.at(i) << " ";
		//cout << endl;

		vector<uint8_t> RVectorVal(256, 0);
		vector<uint8_t> GVectorVal(256, 0);
		vector<uint8_t> BVectorVal(256, 0);

		for (int i = 0; i < RVector.size(); i++) RVectorVal[RVector.at(i)] = i;	//cout << i << "_" << RVector.at(i) << " ";
		for (int i = 0; i < GVector.size(); i++) GVectorVal[GVector.at(i)] = i;
		for (int i = 0; i < BVector.size(); i++) BVectorVal[BVector.at(i)] = i;
		/////////////////////////////////////////////////////////
		/////////////////////////////////////////////////////////
*/

		counter = 0;
		double totalR = 0, totalB = 0, totalGB = 0, totalR2GB = 0; // totalG = 0, totalRG = 0, totalRB = 0,

		for (int i = 0; i < height; i++) {
			for (int j = 0; j < width; j++) {
				R = bufferIn[counter++];
				G = bufferIn[counter++];
				B = bufferIn[counter++];

				totalR += R;
//				totalG += G;
				totalB += B;

//				totalRG += abs(R-G);
				totalGB += abs(G-B);
//				totalRB += abs(R-B);

				totalR2GB += (R + 2*G + B) / 4;
			}
			//cout << endl;
		}

		totalR /= size; totalB /= size; //totalG /= size;
		totalGB /= size; //totalRG /= size; totalRB /= size;
		totalR2GB /= size;

		bool colorSpaceState = false;
//		if (totalRG > 6 || totalR2GB <= 12) colorSpaceState = true;
		if ( (totalGB + totalR2GB) - (totalR + totalB) > -7 ) colorSpaceState = true;

//		cout << "R:" << totalR  << " G:" << totalG  << " B:" << totalB  << endl;
//		cout << "RG:" << totalRG  << " GB:" << totalGB << " RB:" << totalRB << endl;
//		cout << "(R+2G+B)/4:" << " " << totalR2GB << endl;
//		cout << "R%:" << totalR / (totalR+totalG+totalB) << " G%:" << totalG / (totalR+totalG+totalB) << " B%:" << totalB / (totalR+totalG+totalB) << endl;
//		cout << "1->" << totalR + totalB << endl;
//		cout << "2->" << totalGB + totalR2GB << endl;
//		continue;

		counter = 0;

		if (colorSpaceState) {
			for (int i = 0; i < height; i++) {
				for (int j = 0; j < width; j++) {
					R = bufferIn[counter++];
					G = bufferIn[counter++];
					B = bufferIn[counter++];

					Y[i][j] = R;
					U[i][j] = B;
					V[i][j] = R - G;
				}
				//cout << endl;
			}
		}
		else {
			for (int i = 0; i < height; i++) {
				for (int j = 0; j < width; j++) {
					R = bufferIn[counter++];
					G = bufferIn[counter++];
					B = bufferIn[counter++];

					Y[i][j] = (R + 2*G + B) / 4;
					U[i][j] = R - G;
					V[i][j] = B - G;
					//cout << Y[i][j] << " ";
				}
				//cout << endl;
			}
		}

		delete[] bufferIn;

		/////////////////////////////////////////////////////////
		bufferOut = new char[size + 5];
		bufferOut[0] = (width & 0xFF);
		bufferOut[1] = (width >> 8) & 0xFF;
		bufferOut[2] = (height & 0xFF);
		bufferOut[3] = (height >> 8) & 0xFF;
		bufferOut[4] = (colorSpaceState & 0xFF);
		/////////////////////////////////////////////////////////

		int16_t X, P, E, a, b, c, d, e, f, g, delta;
		int16_t KY, KU, KV, EY, EU, EV;
		int16_t dh, dv, dh_, dv_, div1 = 4, div2 = 4;
		uint16_t bitSize, value;

		E = Y[0][0];
		TSGD(E);
		E_Y[0][0] = E;
		process(riceIntValue[7][E], riceBitCount[7][E]);

		E = U[0][0];
		TSGD(E);
		E_U[0][0] = E;
		process(riceIntValue[7][E], riceBitCount[7][E]);

		E = V[0][0];
		TSGD(E);
		E_V[0][0] = E;
		process(riceIntValue[7][E], riceBitCount[7][E]);

//	cout << Y[0][0] << " " << U[0][0] << " " << V[0][0] << endl;
//	cout << golombRice(Y[0][0], 7) << " " << golombRice(U[0][0], 7) << " " << golombRice(V[0][0], 7) << endl;


		/////////////////////////////////////////////////////////
		// Width RLE
		double totalY = 0, totalU = 0, totalV = 0, avgY = 128, avgU = 128, avgV = 128;
		counter = 0;

		for (int j = 1; j < width; j++) {
			counter++;
			if (counter == 14) { counter = 7; totalY /= 2; totalU /= 2; totalV /= 2; }
			///////////////////
			X = Y[0][j];
			P = Y[0][j - 1];
			E = X - P;
			TSGD(E);
			E_Y[0][j] = E;
			KY = LOG(avgY);

			value = riceIntValue[KY][E];
			bitSize = riceBitCount[KY][E];
			if (bitSize <= limit)
				process(value, bitSize);
			else blocking(E, KY);
			//rice_code(E, KY);

			totalY += E;
			avgY = (totalY / counter);

			///////////////////
			X = U[0][j];
			P = U[0][j - 1];
			E = X - P;
			TSGD(E);
			E_U[0][j] = E;
			KU = LOG(avgU);

			value = riceIntValue[KU][E];
			bitSize = riceBitCount[KU][E];
			if (bitSize <= limit)
				process(value, bitSize);
			else blocking(E, KU);
			//rice_code(E, KU);

			totalU += E;
			avgU = (totalU / counter);

			///////////////////
			X = V[0][j];
			P = V[0][j - 1];
			E = X - P;
			TSGD(E);
			E_V[0][j] = E;
			KV = LOG(avgV);

			value = riceIntValue[KV][E];
			bitSize = riceBitCount[KV][E];
			if (bitSize <= limit)
				process(value, bitSize);
			else blocking(E, KV);
			//rice_code(E, KV);

			totalV += E;
			avgV = (totalV / counter);
		}

		/////////////////////////////////////////////////////////
		// Left Height RLE
		totalY = 0; totalU = 0; totalV = 0; avgY = 128; avgU = 128; avgV = 128;
		counter = 0;

		for (int i = 1; i < height; i++) {
			counter++;
			if (counter == 14) { counter = 7; totalY /= 2; totalU /= 2; totalV /= 2; }
			///////////////////
			X = Y[i][0];
			P = Y[i - 1][0];
			E = X - P;
			TSGD(E);
			E_Y[i][0] = E;
			KY = LOG(avgY);

			value = riceIntValue[KY][E];
			bitSize = riceBitCount[KY][E];
			if (bitSize <= limit)
				process(value, bitSize);
			else blocking(E, KY);
			//rice_code(E, KY);

			totalY += E;
			avgY = (totalY / counter);

			///////////////////
			X = U[i][0];
			P = U[i - 1][0];
			E = X - P;
			TSGD(E);
			E_U[i][0] = E;
			KU = LOG(avgU);

			value = riceIntValue[KU][E];
			bitSize = riceBitCount[KU][E];
			if (bitSize <= limit)
				process(value, bitSize);
			else blocking(E, KU);
			//rice_code(E, KU);

			totalU += E;
			avgU = (totalU / counter);

			///////////////////
			X = V[i][0];
			P = V[i - 1][0];
			E = X - P;
			TSGD(E);
			E_V[i][0] = E;
			KV = LOG(avgV);

			value = riceIntValue[KV][E];
			bitSize = riceBitCount[KV][E];
			if (bitSize <= limit)
				process(value, bitSize);
			else blocking(E, KV);
			//rice_code(E, KV);

			totalV += E;
			avgV = (totalV / counter);
		}

		/////////////////////////////////////////////////////////
		// Right Height RLE
		totalY = 0; totalU = 0; totalV = 0; avgY = 128; avgU = 128; avgV = 128;
		counter = 0;

		for (int i = 1; i < height; i++) {
			counter++;
			if (counter == 14) { counter = 7; totalY /= 2; totalU /= 2; totalV /= 2; }
			///////////////////
			X = Y[i][width - 1];
			P = Y[i - 1][width - 1];
			E = X - P;
			TSGD(E);
			E_Y[i][width - 1] = E;
			KY = LOG(avgY);

			value = riceIntValue[KY][E];
			bitSize = riceBitCount[KY][E];
			if (bitSize <= limit)
				process(value, bitSize);
			else blocking(E, KY);
			//rice_code(E, KY);

			totalY += E;
			avgY = (totalY / counter);

			///////////////////
			X = U[i][width - 1];
			P = U[i - 1][width - 1];
			E = X - P;
			TSGD(E);
			E_U[i][width - 1] = E;
			KU = LOG(avgU);

			value = riceIntValue[KU][E];
			bitSize = riceBitCount[KU][E];
			if (bitSize <= limit)
				process(value, bitSize);
			else blocking(E, KU);
			//rice_code(E, KU);

			totalU += E;
			avgU = (totalU / counter);

			///////////////////
			X = V[i][width - 1];
			P = V[i - 1][width - 1];
			E = X - P;
			TSGD(E);
			E_V[i][width - 1] = E;
			KV = LOG(avgV);

			value = riceIntValue[KV][E];
			bitSize = riceBitCount[KV][E];
			if (bitSize <= limit)
				process(value, bitSize);
			else blocking(E, KV);
			//rice_code(E, KV);

			totalV += E;
			avgV = (totalV / counter);
		}

		/////////////////////////////////////////////////////////
		// Width MED
		totalY = 0; totalU = 0; totalV = 0; avgY = 128; avgU = 128; avgV = 128;
		counter = 0;
			for (int j = 1; j < width - 1; j++) {
				counter++;
				if (counter == 14) { counter = 7; totalY /= 2; totalU /= 2; totalV /= 2; }

				//Y Channel
				X = Y[1][j]; a = Y[1][j - 1]; b = Y[0][j]; c = Y[0][j - 1];
				if (c >= max(a, b)) P = min(a, b);
				else if (c <= min(a, b)) P = max(a, b);
				else P = a + b - c;

				EY = X - P;
				//if (EY > 128) EY -= 256; else if (EY <= -128) EY += 256;
				TSGD(EY);
				E_Y[1][j] = EY;
				KY = LOG(avgY);
				value = riceIntValue[KY][EY];
				bitSize = riceBitCount[KY][EY];
				if (bitSize <= limit)
					process(value, bitSize);
				else blocking(EY, KY);//cout << "Y Blocking..." << bitSize << "_";
				//rice_code(EY, KY);

				totalY += EY;
				avgY = ROUNDNUM(totalY / counter * .90);
				/////////////////////////////////////////////////////////

				//U Channel
				X = U[1][j]; a = U[1][j - 1]; b = U[0][j]; c = U[0][j - 1];
				if (c >= max(a, b)) P = min(a, b);
				else if (c <= min(a, b)) P = max(a, b);
				else P = a + b - c;

				EU = X - P;
				//if (EU > 256) EU -= 512; else if (EU <= -256) EU += 512;
				TSGD(EU);
				E_U[1][j] = EU;
				KU = LOG(avgU);
				value = riceIntValue[KU][EU];
				bitSize = riceBitCount[KU][EU];
				if (bitSize <= limit)
					process(value, bitSize);
				else blocking(EU, KU); //cout << "U Blocking..." << bitSize << "_";
				//rice_code(EU, KU);

				totalU += EU;
				avgU = ROUNDNUM(totalU / counter * .90);
				/////////////////////////////////////////////////////////

				//V Channel
				X = V[1][j]; a = V[1][j - 1]; b = V[0][j]; c = V[0][j - 1];
				if (c >= max(a, b)) P = min(a, b);
				else if (c <= min(a, b)) P = max(a, b);
				else P = a + b - c;

				EV = X - P;
				//if (EV > 256) EV -= 512; else if (EV <= -256) EV += 512;
				TSGD(EV);
				E_V[1][j] = EV;
				KV = LOG(avgV);
				value = riceIntValue[KV][EV];
				bitSize = riceBitCount[KV][EV];
				if (bitSize <= limit)
					process(value, bitSize);
				else blocking(EV, KV); //cout << "V Blocking..." << bitSize << "_";
				//rice_code(EV, KV);

				totalV += EV;
				avgV = ROUNDNUM(totalV / counter * .90);
			}

		/////////////////////////////////////////////////////////
		// Height MED
		totalY = 0; totalU = 0; totalV = 0; avgY = 128; avgU = 128; avgV = 128;
		counter = 0;
			for (int i = 2; i < height; i++) {
				counter++;
				if (counter == 14) { counter = 7; totalY /= 2; totalU /= 2; totalV /= 2; }

				//Y Channel
				X = Y[i][1]; a = Y[i][0]; b = Y[i-1][1]; c = Y[i-1][0];
				if (c >= max(a, b)) P = min(a, b);
				else if (c <= min(a, b)) P = max(a, b);
				else P = a + b - c;

				EY = X - P;
				//if (EY > 128) EY -= 256; else if (EY <= -128) EY += 256;
				TSGD(EY);
				E_Y[i][1] = EY;
				KY = LOG(avgY);
				value = riceIntValue[KY][EY];
				bitSize = riceBitCount[KY][EY];
				if (bitSize <= limit)
					process(value, bitSize);
				else blocking(EY, KY);//cout << "Y Blocking..." << bitSize << "_";
				//rice_code(EY, KY);

				totalY += EY;
				avgY = ROUNDNUM(totalY / counter * .90);
				/////////////////////////////////////////////////////////

				//U Channel
				X = U[i][1]; a = U[i][0]; b = U[i-1][1]; c = U[i-1][0];
				if (c >= max(a, b)) P = min(a, b);
				else if (c <= min(a, b)) P = max(a, b);
				else P = a + b - c;

				EU = X - P;
				//if (EU > 256) EU -= 512; else if (EU <= -256) EU += 512;
				TSGD(EU);
				E_U[i][1] = EU;
				KU = LOG(avgU);
				value = riceIntValue[KU][EU];
				bitSize = riceBitCount[KU][EU];
				if (bitSize <= limit)
					process(value, bitSize);
				else blocking(EU, KU); //cout << "U Blocking..." << bitSize << "_";
				//rice_code(EU, KU);

				totalU += EU;
				avgU = ROUNDNUM(totalU / counter * .90);
				/////////////////////////////////////////////////////////

				//V Channel
				X = V[i][1]; a = V[i][0]; b = V[i-1][1]; c = V[i-1][0];
				if (c >= max(a, b)) P = min(a, b);
				else if (c <= min(a, b)) P = max(a, b);
				else P = a + b - c;

				EV = X - P;
				//if (EV > 256) EV -= 512; else if (EV <= -256) EV += 512;
				TSGD(EV);
				E_V[i][1] = EV;
				KV = LOG(avgV);
				value = riceIntValue[KV][EV];
				bitSize = riceBitCount[KV][EV];
				if (bitSize <= limit)
					process(value, bitSize);
				else blocking(EV, KV); //cout << "V Blocking..." << bitSize << "_";
				//rice_code(EV, KV);

				totalV += EV;
				avgV = ROUNDNUM(totalV / counter * .90);
			}
		/////////////////////////////////////////////////////////

		/////////////////////////////////////////////////////////
		/*
			  ef
			 cbd
			gaX
		*/
		/////////////////////////////////////////////////////////

		int C, Q, CC;
		const uint16_t contextSize = 8192;
		int Y_Error[contextSize]; int U_Error[contextSize]; int V_Error[contextSize];
		int Y_Counter[contextSize]; int U_Counter[contextSize]; int V_Counter[contextSize];
		int YY_Error[contextSize]; int UU_Error[contextSize]; int VV_Error[contextSize];
		int YY_Counter[contextSize]; int UU_Counter[contextSize]; int VV_Counter[contextSize];

		for (int i=0; i<contextSize; i++) {
			Y_Error[i] = 0; U_Error[i] = 0; V_Error[i] = 0;
			Y_Counter[i] = 4; U_Counter[i] = 4; V_Counter[i] = 4;
			YY_Error[i] = 8; UU_Error[i] = 8; VV_Error[i] = 8;
			YY_Counter[i] = 1; UU_Counter[i] = 1; VV_Counter[i] = 1;
		}

		bitset<13> YQBitset;
		bitset<13> UQBitset;
		bitset<13> VQBitset;

		for (int i = 2; i < height; i++) {
			for (int j = 2; j < width - 1; j++) {

				//Y Channel
				X = Y[i][j]; a = Y[i][j - 1]; b = Y[i - 1][j]; c = Y[i - 1][j - 1]; d = Y[i - 1][j + 1]; e = Y[i - 2][j]; f = Y[i - 2][j + 1]; g = Y[i][j - 2];

				dh = abs(a - g) + abs(b - c) + abs(d - b);
				dv = abs(a - c) + abs(b - e) + abs(d - f);
				delta = (dh + dv + (E_Y[i - 1][j]) + (E_Y[i][j - 1])) / 2;

				if (dh==0) P=a;
				else if (dv==0) P=b;
				else {
					dh_ = (a+d) - (c+g);
					dv_ = (a+b+d) - (c+e+f);
					if ( dh - dv > delta ) P = b + dv_ / div1;
					else if ( dh - dv < -delta ) P = a + dh_ / div2;
					else P = ( a + b + (dh_ + dv_) / 5) / 2;

					if (P > 255) P = 255; else if (P < 0) P = 0;
				}
				EY = X - P;

				YQBitset.reset();
				if (E_Y[i - 1][j] >= E_Y[i][j - 1]) YQBitset[12] = 1;
				if (a + d - b >= P) YQBitset[11] = 1;
				if (a + b - c >= P) YQBitset[10] = 1;
				if (2*a - g >= P) YQBitset[9] = 1;
				if (2*b - e >= P) YQBitset[8] = 1;
				if (dh >= dv) YQBitset[7] = 1;
				if (d > P) YQBitset[6] = 1;
				if (c > P) YQBitset[5] = 1;
				if (b > P) YQBitset[4] = 1;
				if (a > P) YQBitset[3] = 1;

				// if (delta >= 0 && delta < 5) Q = 0;
				if (delta >= 5 && delta < 15) YQBitset[0] = 1;
				else if (delta >= 15 && delta < 25) YQBitset[1] = 1;
				else if (delta >= 25 && delta < 42) { YQBitset[0] = 1; YQBitset[1] = 1; }
				else if (delta >= 42 && delta < 60) YQBitset[2] = 1;
				else if (delta >= 60 && delta < 85) { YQBitset[0] = 1; YQBitset[2] = 1; }
				else if (delta >= 85 && delta < 140) { YQBitset[1] = 1; YQBitset[2] = 1; }
				else if (delta >= 140) { YQBitset[0] = 1; YQBitset[1] = 1; YQBitset[2] = 1; }
				Q = YQBitset.to_ulong();

				C = Y_Error[Q] / Y_Counter[Q];
				P += C;
				if (P > 255) P = 255; else if (P < 0) P = 0;
				E = X - P;

				if (Y_Error[Q] < 0) E = -E;
//				if (E > 128) E -= 256; else if (E <= -128) E += 256;

				if (abs(E) < 24) {
					Y_Counter[Q] ++;
					Y_Error[Q] += EY;
				}
				if (Y_Counter[Q] >= 256) { Y_Counter[Q] = 128; Y_Error[Q] /= 2; }

				TSGD(E);
				E_Y[i][j] = E;

				CC = ROUNDNUM(YY_Error[Q] / (float)YY_Counter[Q]);
				YY_Counter[Q] ++;
				YY_Error[Q] += E;
				if (YY_Counter[Q] >= 128) { YY_Counter[Q] = 64; YY_Error[Q] /= 2; }

				KY = LOG(CC);

				value = riceIntValue[KY][E];
				bitSize = riceBitCount[KY][E];
				if (bitSize <= limit)
					process(value, bitSize);
				else blocking(E, KY);

				/////////////////////////////////////////////////////////

				//U Channel
				X = U[i][j]; a = U[i][j - 1]; b = U[i - 1][j]; c = U[i - 1][j - 1]; d = U[i - 1][j + 1]; e = U[i - 2][j]; f = U[i - 2][j + 1]; g = U[i][j - 2];

				dh = abs(a - g) + abs(b - c) + abs(d - b);
				dv = abs(a - c) + abs(b - e) + abs(d - f);
				delta = (dh + dv + (E_U[i-1][j]) + (E_U[i][j-1])) / 2;

				if (dh==0) P=a;
				else if (dv==0) P=b;
				else {
					dh_ = (a+d) - (c+g);
					dv_ = (a+b+d) - (c+e+f);
					if ( dh - dv > delta ) P = b + dv_ / div1;
					else if ( dh - dv < -delta ) P = a + dh_ / div2;
					else P = ( a + b + (dh_ + dv_) / 8) / 2;

					if (P > 255) P = 255;
					if (!colorSpaceState) { if (P < -255) P = -255; }
					else { if (P < 0) P = 0; }

//					if (P > 255) P = 255; else if (P < -255) P = -255;
				}
				EU = X - P;

				UQBitset.reset();
				if (E_U[i - 1][j] >= E_U[i][j - 1]) UQBitset[12] = 1;
				if (a + d - b >= P) UQBitset[11] = 1;
				if (a + b - c >= P) UQBitset[10] = 1;
				if (2*a - g >= P) UQBitset[9] = 1;
				if (2*b - e >= P) UQBitset[8] = 1;
				if (dh >= dv) UQBitset[7] = 1;
				if (d > P) UQBitset[6] = 1;
				if (c > P) UQBitset[5] = 1;
				if (b > P) UQBitset[4] = 1;
				if (a > P) UQBitset[3] = 1;

				// if (delta >= 0 && delta < 5) Q = 0;
				if (delta >= 5 && delta < 15) UQBitset[0] = 1;
				else if (delta >= 15 && delta < 25) UQBitset[1] = 1;
				else if (delta >= 25 && delta < 42) { UQBitset[0] = 1; UQBitset[1] = 1; }
				else if (delta >= 42 && delta < 60) UQBitset[2] = 1;
				else if (delta >= 60 && delta < 85) { UQBitset[0] = 1; UQBitset[2] = 1; }
				else if (delta >= 85 && delta < 140) { UQBitset[1] = 1; UQBitset[2] = 1; }
				else if (delta >= 140) { UQBitset[0] = 1; UQBitset[1] = 1; UQBitset[2] = 1; }
				Q = UQBitset.to_ulong();

				C = U_Error[Q] / U_Counter[Q];
				P += C;

				if (P > 255) P = 255;
				if (!colorSpaceState) { if (P < -255) P = -255; }
				else { if (P < 0) P = 0; }

//				if (P > 255) P = 255; else if (P < -255) P = -255;

				E = X - P;

				if (U_Error[Q]<0) E = -E;
//				if (E > 256) E -= 512; else if (E <= -256) E += 512;

				if (abs(E) < 24) {
					U_Counter[Q] ++;
					U_Error[Q] += EU;
				}
				if (U_Counter[Q] >= 512) { U_Counter[Q] = 256; U_Error[Q] /= 2; }

				TSGD(E);
				E_U[i][j] = E;

				CC = ROUNDNUM(UU_Error[Q] / (float)UU_Counter[Q]);
				UU_Counter[Q] ++;
				UU_Error[Q] += E;
				if (UU_Counter[Q] >= 128) { UU_Counter[Q] = 64; UU_Error[Q] /= 2; }

				KU = LOG(CC);

				value = riceIntValue[KU][E];
				bitSize = riceBitCount[KU][E];
				if (bitSize <= limit)
					process(value, bitSize);
				else blocking(E, KU);

				/////////////////////////////////////////////////////////

				//V Channel
				X = V[i][j]; a = V[i][j - 1]; b = V[i - 1][j]; c = V[i - 1][j - 1]; d = V[i - 1][j + 1]; e = V[i - 2][j]; f = V[i - 2][j + 1]; g = V[i][j - 2];

				dh = abs(a - g) + abs(b - c) + abs(d - b);
				dv = abs(a - c) + abs(b - e) + abs(d - f);
				delta = (dh + dv + (E_V[i-1][j]) + (E_V[i][j-1])) / 2;

				if (dh==0) P=a;
				else if (dv==0) P=b;
				else {
					dh_ = (a+d) - (c+g);
					dv_ = (a+b+d) - (c+e+f);
					if ( dh - dv > delta ) P = b + dv_ / div1;
					else if ( dh - dv < -delta ) P = a + dh_ / div2;
					else P = ( a + b + (dh_ + dv_) / 8) / 2;

					if (P > 255) P = 255; else if (P < -255) P = -255;
				}
				EV = X - P;

				VQBitset.reset();
				if (E_V[i - 1][j] >= E_V[i][j - 1]) VQBitset[12] = 1;
				if (a + d - b >= P) VQBitset[11] = 1;
				if (a + b - c >= P) VQBitset[10] = 1;
				if (2*a - g >= P) VQBitset[9] = 1;
				if (2*b - e >= P) VQBitset[8] = 1;
				if (dh >= dv) VQBitset[7] = 1;
				if (d > P) VQBitset[6] = 1;
				if (c > P) VQBitset[5] = 1;
				if (b > P) VQBitset[4] = 1;
				if (a > P) VQBitset[3] = 1;

				// if (delta >= 0 && delta < 5) Q = 0;
				if (delta >= 5 && delta < 15) VQBitset[0] = 1;
				else if (delta >= 15 && delta < 25) VQBitset[1] = 1;
				else if (delta >= 25 && delta < 42) { VQBitset[0] = 1; VQBitset[1] = 1; }
				else if (delta >= 42 && delta < 60) VQBitset[2] = 1;
				else if (delta >= 60 && delta < 85) { VQBitset[0] = 1; VQBitset[2] = 1; }
				else if (delta >= 85 && delta < 140) { VQBitset[1] = 1; VQBitset[2] = 1; }
				else if (delta >= 140) { VQBitset[0] = 1; VQBitset[1] = 1; VQBitset[2] = 1; }
				Q = VQBitset.to_ulong();

				C = V_Error[Q] / V_Counter[Q];
				P += C;
				if (P > 255) P = 255; else if (P < -255) P = -255;
				E = X - P;

				if (V_Error[Q]<0) E = -E;
//				if (E > 256) E -= 512; else if (E <= -256) E += 512;

				if (abs(E) < 24) {
					V_Counter[Q] ++;
					V_Error[Q] += EV;
				}
				if (V_Counter[Q] >= 512) { V_Counter[Q] = 256; V_Error[Q] /= 2; }

				TSGD(E);
				E_V[i][j] = E;

				CC = ROUNDNUM(VV_Error[Q] / (float)VV_Counter[Q]);
				VV_Counter[Q] ++;
				VV_Error[Q] += E;
				if (VV_Counter[Q] >= 128) { VV_Counter[Q] = 64; VV_Error[Q] /= 2; }

				KV = LOG(CC);

				value = riceIntValue[KV][E];
				bitSize = riceBitCount[KV][E];
				if (bitSize <= limit)
					process(value, bitSize);
				else blocking(E, KV);
				/////////////////////////////////////////////////////////
			}
		}


		/////////////////////////////////////////////////////////
		if (totalSize > 0) {
			//cout << totalSize << " " << buff << endl;
			buff <<= (limit - totalSize);

			bufferOut[byteCount++] = (buff >> 56) & 0xFF;
			bufferOut[byteCount++] = (buff >> 48) & 0xFF;
			bufferOut[byteCount++] = (buff >> 40) & 0xFF;
			bufferOut[byteCount++] = (buff >> 32) & 0xFF;
			bufferOut[byteCount++] = (buff >> 24) & 0xFF;
			bufferOut[byteCount++] = (buff >> 16) & 0xFF;
			bufferOut[byteCount++] = (buff >>  8) & 0xFF;
			bufferOut[byteCount++] = (buff      ) & 0xFF;
			//byteCount += 8;

		}
		/////////////////////////////////////////////////////////

		// Deallocate memory by deleting
		for(int i = 0; i < height; ++i) { delete [] Y[i]; delete [] U[i]; delete [] V[i]; }
		delete [] Y; delete [] U; delete [] V;

		for(int i = 0; i < height; ++i) { delete [] E_Y[i]; delete [] E_U[i]; delete [] E_V[i]; }
		delete [] E_Y; delete [] E_U; delete [] E_V;

		/////////////////////////////////////////////////////////
		ofstream fileOut(fileOutputList.at(k), ios::out | ios::binary);
		fileOut.write(bufferOut, byteCount);
		delete[] bufferOut;
		fileOut.close();
		/////////////////////////////////////////////////////////

		cout << byteCount << " bytes" << endl;
		generalTotalSize += byteCount;

//		time = static_cast<double>(clock() - startTime) / CLOCKS_PER_SEC;
//		cout << time << " seconds" << endl;

	} // batch proccess

	time = static_cast<double>(clock() - startTime) / CLOCKS_PER_SEC;
	cout << "-----------" << endl;
	cout << "Total Time: " << time << " seconds" << endl;
	cout << "Total Size: " << generalTotalSize << " bytes" << endl;

	return 0;
}
