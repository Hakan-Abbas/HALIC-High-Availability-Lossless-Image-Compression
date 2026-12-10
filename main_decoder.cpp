#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <dirent.h>
#include <vector>

#define ROUNDNUM(x) ((int)(x + 0.5f))
#define INVERSE_TSGD(E) ( (E & 1) ? E = (E + 1) / 2 : E = -E / 2 )

using namespace std;

static uint64_t bitCounter;
static uint8_t* vec;

static inline uint16_t decodeRice(uint16_t K) {
	uint16_t q = 0, m, r = 0;
	m =  1 << K;
	while (vec[bitCounter++] == 0) q++;
	for (int i = K - 1; i >= 0; i--) r += ( ( (bool)vec[bitCounter++] ) << i);
//	cout << q << " " << r << " " << endl;
	return q * m + r;
}

void findAndReplaceAll(string& data, string toSearch, string replaceStr)
{
	// Get the first occurrence
	size_t pos = data.find(toSearch);
	// Repeat till end is reached
    while( pos != string::npos)
	{
		// Replace this occurrence of Sub String
		data.replace(pos, toSearch.size(), replaceStr);
		// Get the next occurrence from the current position
		pos =data.find(toSearch, pos + replaceStr.size());
	}
}
/*
static inline void inverseTSGD(int16_t& E)
{
	if (E & 1) E = (E + 1) / 2;
	else E = -E / 2;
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
	if (argc != 4) { cout << "Please use \"halic_decoder.exe input output -type\" format!" << endl; return 0; }
    string input = argv[1], output = argv[2], fileType = argv[3];

		if (fileType == "-gdc") {
			findAndReplaceAll(input, "\\", "/");
			findAndReplaceAll(output, "\\", "/");

			ifstream fileIn(input, ios::in | ios::binary | ios::ate);
			if (!fileIn.is_open()) { cout << "File not read" << endl; return 0; }

			uint32_t size = fileIn.tellg();
			fileIn.seekg(3, ios::beg);
			char* bufferIn = new char[size - 3];
			fileIn.read(bufferIn, size - 3);
			fileIn.close();

			ofstream fileOut(output, ios::out | ios::binary);
			fileOut.write(bufferIn, size -3);
			delete[] bufferIn;
			fileOut.close();

			return 0;
		}
*/

	vector <string> fileInputList, fileOutputList;
	bool fileOrDirectory = false; // file:true, directory:false

	string input, output;
	input = output = "C:/Qt/Qt Projects/TEST_IMAGES/images40";
//	input = output = "C:/Users/Hakan/source/repos/ConsoleApplication1/test/t";
//  input = output = "C:/Qt/Projects/Mingw_Vs";

	string extension = input.substr(input.size() - 6, 6);
	if (extension == ".halic") fileOrDirectory = true; // file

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
				if (name.size() > 6) {
					name = name.substr(name.size() - 6, 6);
					//cout << name << " ";
					if (name == ".halic") {
						fileInputList.push_back(input + entry->d_name);
						fileOutputList.push_back(output + entry->d_name + ".ppm"); // pnm
					}
				}
			}
			closedir(directory);
		}

	/////////////////////////////////////////////////////////

	uint64_t generalTotalSize = 0;

	for (uint16_t k = 0; k < fileInputList.size(); k++) {

		string path = fileInputList.at(k);
		cout << path << endl;

		/////////////////////////////////////////////////////////
		ifstream fileIn(path, ios::in | ios::binary | ios::ate);
		if (!fileIn.is_open()) { cout << "File not read" << endl; return 0; }

		uint32_t fileSize = fileIn.tellg();
		fileIn.seekg(0, ios::beg);

		char bufferHeader[5];
		fileIn.read(bufferHeader, 5);

		uint16_t width = (bufferHeader[0] & 0xFF) | (bufferHeader[1] << 8);
		uint16_t height = (bufferHeader[2] & 0xFF) | (bufferHeader[3] << 8);
		bool colorSpaceState = bufferHeader[4];
//		cout << width << "_" << height << " " << colorSpaceState << endl;

		fileSize -= 5;
		fileIn.seekg(5, ios::beg);
		char* bufferIn = new char[fileSize];
		fileIn.read(bufferIn, fileSize);
		fileIn.close();

		/////////////////////////////////////////////////////////
		//Writing Header...

		string widthStr = to_string(width);
		string heightStr = to_string(height);
        //cout << widthStr.size() << " " << heightStr.size() << endl;
		uint8_t headerSize = 9 + widthStr.size() + heightStr.size();
        //cout << "HeaderSize:" << (int)headerSize << endl;
		uint32_t newFileSize = width * height * 3 + headerSize;
		char* bufferOut = new char[newFileSize];

		uint64_t counter = 0;

		bufferOut[counter] = 80; counter++;
		bufferOut[counter] = 54; counter++;
		bufferOut[counter] = 10; counter++;

		for (uint8_t i = 0; i < widthStr.size(); i++) { bufferOut[counter] = widthStr.at(i); counter++; }
		bufferOut[counter] = 32; counter++;
		for (uint8_t i = 0; i < heightStr.size(); i++) { bufferOut[counter] = heightStr.at(i); counter++; }

		bufferOut[counter] = 10; counter++;
		bufferOut[counter] = 50; counter++;
		bufferOut[counter] = 53; counter++;
		bufferOut[counter] = 53; counter++;
		bufferOut[counter] = 10; counter++;
//		cout << width << " " << height << " " << " " << (int)headerSize << " " << " " << fileSize << " " << newFileSize << endl;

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
		/////////////////////////////////////////////////////////

		counter = 0;
		bitCounter = 0;
		vec = new uint8_t[fileSize * 8];

		for (uint64_t i = 0; i < fileSize; i++) {
			for (int j = 7; j >= 0; j--) {
				vec[counter++] = bufferIn[i] & (1 << j);
				//cout << bit << "->" << vec.at(counter-1) << " ";
			}
		}
		delete[] bufferIn;
		/////////////////////////////////////////////////////////
		/////////////////////////////////////////////////////////

		int16_t P, E, a, b, c, d, e, f, g, delta;
		int16_t KY, KU, KV, EY, EU, EV;
		int16_t dh, dv, dh_, dv_, div1 = 4, div2 = 4;

		E = decodeRice(7);
		E_Y[0][0] = E;
		INVERSE_TSGD(E);
		Y[0][0] = E;

		E = decodeRice(7);
		E_U[0][0] = E;
		INVERSE_TSGD(E);
		U[0][0] = E;

		E = decodeRice(7);
		E_V[0][0] = E;
		INVERSE_TSGD(E);
		V[0][0] = E;

//		cout << Y[0][0] << " " << U[0][0] << " " << V[0][0] << endl;
        /////////////////////////////////////////////////////////
		// Width RLE
		double totalY = 0, totalU = 0, totalV = 0, avgY = 128, avgU = 128, avgV = 128;
		counter = 0;

		for (int j = 1; j < width; j++) {
			counter++;
			if (counter == 14) { counter = 7; totalY /= 2; totalU /= 2; totalV /= 2; }
			///////////////////
			KY = LOG(avgY);
			E = decodeRice(KY);
            E_Y[0][j] = E;
			totalY += E;
			avgY = (totalY / counter);

			INVERSE_TSGD(E);

			Y[0][j] = E + Y[0][j - 1];

			///////////////////
			KU = LOG(avgU);
			E = decodeRice(KU);
            E_U[0][j] = E;
			totalU += E;
			avgU = (totalU / counter);

			INVERSE_TSGD(E);

			U[0][j] = E + U[0][j - 1];
//			cout << U[0][j] << " " << KU << endl;

			///////////////////
			KV = LOG(avgV);
			E = decodeRice(KV);
            E_V[0][j] = E;
			totalV += E;
			avgV = (totalV / counter);

			INVERSE_TSGD(E);

			V[0][j] = E + V[0][j - 1];
//			cout << V[0][j] << " " << KV << endl;
		}

		/////////////////////////////////////////////////////////
		// Left Height RLE
		totalY = 0, totalU = 0, totalV = 0, avgY = 128, avgU = 128, avgV = 128;
		counter = 0;

		for (int i = 1; i < height; i++) {
			counter++;
			if (counter == 14) { counter = 7; totalY /= 2; totalU /= 2; totalV /= 2; }
			///////////////////
			KY = LOG(avgY);
			E = decodeRice(KY);
            E_Y[i][0] = E;
			totalY += E;
			avgY = (totalY / counter);

			INVERSE_TSGD(E);

			Y[i][0] = E + Y[i - 1][0];

			///////////////////
			KU = LOG(avgU);
			E = decodeRice(KU);
            E_U[i][0] = E;
			totalU += E;
			avgU = (totalU / counter);

			INVERSE_TSGD(E);

			U[i][0] = E + U[i - 1][0];
//			cout << U[i][0] << " " << KU << endl;

			///////////////////
			KV = LOG(avgV);
			E = decodeRice(KV);
            E_V[i][0] = E;
			totalV += E;
			avgV = (totalV / counter);

			INVERSE_TSGD(E);

			V[i][0] = E + V[i - 1][0];
//			cout << V[i][0] << " " << KV << endl;
		}

		/////////////////////////////////////////////////////////
		// Right Height RLE
		totalY = 0, totalU = 0, totalV = 0, avgY = 128, avgU = 128, avgV = 128;
		counter = 0;

		for (int i = 1; i < height; i++) {
			counter++;
			if (counter == 14) { counter = 7; totalY /= 2; totalU /= 2; totalV /= 2; }
			///////////////////
			KY = LOG(avgY);
			E = decodeRice(KY);
            E_Y[i][width - 1] = E;
			totalY += E;
			avgY = (totalY / counter);

			INVERSE_TSGD(E);

			Y[i][width - 1] = E + Y[i - 1][width - 1];
//			cout << Y[i][0] << " " << KY << endl;

			///////////////////
			KU = LOG(avgU);
			E = decodeRice(KU);
            E_U[i][width - 1] = E;
			totalU += E;
			avgU = (totalU / counter);

			INVERSE_TSGD(E);

			U[i][width - 1] = E + U[i - 1][width - 1];
//			cout << U[i][0] << " " << KU << endl;

			///////////////////
			KV = LOG(avgV);
			E = decodeRice(KV);
            E_V[i][width - 1] = E;
			totalV += E;
			avgV = (totalV / counter);

			INVERSE_TSGD(E);

			V[i][width - 1] = E + V[i - 1][width - 1];
//			cout << V[i][0] << " " << KV << endl;
		}

		/////////////////////////////////////////////////////////
		// Width MED
		totalY = 0, totalU = 0, totalV = 0, avgY = 128, avgU = 128, avgV = 128;
		counter = 0;

		for (int j = 1; j < width - 1; j++) {
            counter++;
            if (counter == 14) { counter = 7; totalY /= 2; totalU /= 2; totalV /= 2; }

            //Y Channel
			a = Y[1][j - 1]; b = Y[0][j]; c = Y[0][j - 1];

            if (c >= max(a, b)) P = min(a, b);
            else if (c <= min(a, b)) P = max(a, b);
            else P = a + b - c;

            KY = LOG(avgY);
            EY = decodeRice(KY);
            E_Y[1][j] = EY;

            totalY += EY;
            avgY = ROUNDNUM(totalY / counter * .90);

            INVERSE_TSGD(EY);

			Y[1][j] = P + EY;
            /////////////////////////////////////////////////////////

            //U Channel
			a = U[1][j - 1]; b = U[0][j]; c = U[0][j - 1];

            if (c >= max(a, b)) P = min(a, b);
            else if (c <= min(a, b)) P = max(a, b);
            else P = a + b - c;

            KU = LOG(avgU);
            EU = decodeRice(KU);
            E_U[1][j] = EU;

            totalU += EU;
            avgU = ROUNDNUM(totalU / counter * .90);

            INVERSE_TSGD(EU);

            U[1][j] = P + EU; //cout << U[i][j] << " ";
            /////////////////////////////////////////////////////////

            //V Channel
			a = V[1][j - 1]; b = V[0][j]; c = V[0][j - 1];

            if (c >= max(a, b)) P = min(a, b);
            else if (c <= min(a, b)) P = max(a, b);
            else P = a + b - c;

            KV = LOG(avgV);
            EV = decodeRice(KV);
            E_V[1][j] = EV;

            totalV += EV;
            avgV = ROUNDNUM(totalV / counter * .90);

            INVERSE_TSGD(EV);

            V[1][j] = P + EV; //cout << V[i][j] << " ";
            /////////////////////////////////////////////////////////
		}

		/////////////////////////////////////////////////////////
		// Height MED
		totalY = 0, totalU = 0, totalV = 0, avgY = 128, avgU = 128, avgV = 128;
		counter = 0;

		for (int i = 2; i < height; i++) {
            counter++;
            if (counter == 14) { counter = 7; totalY /= 2; totalU /= 2; totalV /= 2; }

            //Y Channel
			a = Y[i][0]; b = Y[i-1][1]; c = Y[i-1][0];

            if (c >= max(a, b)) P = min(a, b);
            else if (c <= min(a, b)) P = max(a, b);
            else P = a + b - c;

            KY = LOG(avgY);
            EY = decodeRice(KY);
            E_Y[i][1] = EY;

            totalY += EY;
            avgY = ROUNDNUM(totalY / counter * .90);

            INVERSE_TSGD(EY);

			Y[i][1] = P + EY;
            /////////////////////////////////////////////////////////

            //U Channel
			a = U[i][0]; b = U[i-1][1]; c = U[i-1][0];

            if (c >= max(a, b)) P = min(a, b);
            else if (c <= min(a, b)) P = max(a, b);
            else P = a + b - c;

            KU = LOG(avgU);
            EU = decodeRice(KU);
            E_U[i][1] = EU;

            totalU += EU;
            avgU = ROUNDNUM(totalU / counter * .90);

            INVERSE_TSGD(EU);

            U[i][1] = P + EU; //cout << U[i][j] << " ";
            /////////////////////////////////////////////////////////

            //V Channel
			a = V[i][0]; b = V[i-1][1]; c = V[i-1][0];

            if (c >= max(a, b)) P = min(a, b);
            else if (c <= min(a, b)) P = max(a, b);
            else P = a + b - c;

            KV = LOG(avgV);
            EV = decodeRice(KV);
            E_V[i][1] = EV;

            totalV += EV;
            avgV = ROUNDNUM(totalV / counter * .90);

            INVERSE_TSGD(EV);

            V[i][1] = P + EV; //cout << V[i][j] << " ";
            /////////////////////////////////////////////////////////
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
		int Y_Error[8192]; int U_Error[8192]; int V_Error[8192];
		int Y_Counter[8192]; int U_Counter[8192]; int V_Counter[8192];
		int YY_Error[8192]; int UU_Error[8192]; int VV_Error[8192];
		int YY_Counter[8192]; int UU_Counter[8192]; int VV_Counter[8192];

		for (int i=0; i<8192; i++) {
			Y_Error[i] = 0; U_Error[i] = 0; V_Error[i] = 0;
			Y_Counter[i] = 4; U_Counter[i] = 4; V_Counter[i] = 4;
			YY_Error[i] = 8; UU_Error[i] = 8; VV_Error[i] = 8;
			YY_Counter[i] = 1; UU_Counter[i] = 1; VV_Counter[i] = 1;
		}

        for (int i = 2; i < height; i++) {
			for (int j = 2; j < width - 1; j++) {

				//Y Channel
				a = Y[i][j - 1]; b = Y[i - 1][j]; c = Y[i - 1][j - 1]; d = Y[i - 1][j + 1]; e = Y[i - 2][j]; f = Y[i - 2][j + 1]; g = Y[i][j - 2];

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

				EY = P;

				Q = 0;
				if (E_Y[i - 1][j] >= E_Y[i][j - 1]) Q += 4096;
				if (a + d - b >= P) Q += 2048;
				if (a + b - c >= P) Q += 1024;
				if (2*a - g >= P) Q += 512;
				if (2*b - e >= P) Q += 256;
				if (dh >= dv) Q += 128;
				if (d > P) Q += 64;
				if (c > P) Q += 32;
				if (b > P) Q += 16;
				if (a > P) Q += 8;

				// if (delta >= 0 && delta < 5) Q = 0;
				if (delta >= 5 && delta < 15) Q +=1;
				else if (delta >= 15 && delta < 25) Q +=2;
				else if (delta >= 25 && delta < 42) Q +=3;
				else if (delta >= 42 && delta < 60) Q +=4;
				else if (delta >= 60 && delta < 85) Q +=5;
				else if (delta >= 85 && delta < 140) Q +=6;
				else if (delta >= 140) Q +=7;

				CC = ROUNDNUM(YY_Error[Q] / (float)YY_Counter[Q]);
				YY_Counter[Q] ++;

				KY = LOG(CC);
				E = decodeRice(KY);
				E_Y[i][j] = E;

				YY_Error[Q] += E;
				if (YY_Counter[Q] >= 128) { YY_Counter[Q] = 64; YY_Error[Q] /= 2; }

				INVERSE_TSGD(E);

				C = Y_Error[Q] / Y_Counter[Q];
				P += C;
				if (P > 255) P = 255; else if (P < 0) P = 0;

				if (Y_Error[Q] < 0) E = -E;

				Y[i][j] = P + E;
				EY = Y[i][j] - EY;

				if (abs(E) < 24) {
					Y_Counter[Q] ++;
					Y_Error[Q] += EY;
				}
				if (Y_Counter[Q] >= 256) { Y_Counter[Q] = 128; Y_Error[Q] /= 2; }

				/////////////////////////////////////////////////////////
				//U Channel
				a = U[i][j - 1]; b = U[i - 1][j]; c = U[i - 1][j - 1]; d = U[i - 1][j + 1]; e = U[i - 2][j]; f = U[i - 2][j + 1]; g = U[i][j - 2];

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

//					if (P > 255) P = 255; else if (P < -255) P = -255;
					if (P > 255) P = 255;
					if (!colorSpaceState) { if (P < -255) P = -255; }
					else { if (P < 0) P = 0; }
				}

				EU = P;

				Q = 0;
				if (E_U[i - 1][j] >= E_U[i][j - 1]) Q += 4096;
				if (a + d - b >= P) Q += 2048;
				if (a + b - c >= P) Q += 1024;
				if (2*a - g >= P) Q += 512;
				if (2*b - e >= P) Q += 256;
				if (dh >= dv) Q += 128;
				if (d > P) Q += 64;
				if (c > P) Q += 32;
				if (b > P) Q += 16;
				if (a > P) Q += 8;

				if (delta >= 5 && delta < 15) Q +=1;
				else if (delta >= 15 && delta < 25) Q +=2;
				else if (delta >= 25 && delta < 42) Q +=3;
				else if (delta >= 42 && delta < 60) Q +=4;
				else if (delta >= 60 && delta < 85) Q +=5;
				else if (delta >= 85 && delta < 140) Q +=6;
				else if (delta >= 140) Q +=7;

				CC = ROUNDNUM(UU_Error[Q] / (float)UU_Counter[Q]);
				UU_Counter[Q] ++;

				KU = LOG(CC);
				E = decodeRice(KU);
				E_U[i][j] = E;

				UU_Error[Q] += E;
				if (UU_Counter[Q] >= 128) { UU_Counter[Q] = 64; UU_Error[Q] /= 2; }

				INVERSE_TSGD(E);

				C = U_Error[Q] / U_Counter[Q];
				P += C;

				if (P > 255) P = 255;
				if (!colorSpaceState) { if (P < -255) P = -255; }
				else { if (P < 0) P = 0; }
//				if (P > 255) P = 255; else if (P < -255) P = -255;

				if (U_Error[Q] < 0) E = -E;

				U[i][j] = P + E;
				EU = U[i][j] - EU;

				if (abs(E) < 24) {
					U_Counter[Q] ++;
					U_Error[Q] += EU;
				}

				if (U_Counter[Q] >= 512) { U_Counter[Q] = 256; U_Error[Q] /= 2; }

				/////////////////////////////////////////////////////////
				//V Channel
				a = V[i][j - 1]; b = V[i - 1][j]; c = V[i - 1][j - 1]; d = V[i - 1][j + 1]; e = V[i - 2][j]; f = V[i - 2][j + 1]; g = V[i][j - 2];

				dh = abs(a - g) + abs(b - c) + abs(d - b);
				dv = abs(a - c) + abs(b - e) + abs(d - f);
				delta = (dh + dv + (E_V[i-1][j]) + (E_V[i][j-1])) / 2;

				if (dh==0) P=a;
				else if (dv==0) P=b;
				else { // abs(E_G) > xx2
					dh_ = (a+d) - (c+g);
					dv_ = (a+b+d) - (c+e+f);
					if ( dh - dv > delta ) P = b + dv_ / div1;
					else if ( dh - dv < -delta ) P = a + dh_ / div2;
					else P = ( a + b + (dh_ + dv_) / 8) / 2;

					if (P > 255) P = 255; else if (P < -255) P = -255;
				}

				EV = P;

				Q = 0;
				if (E_V[i - 1][j] >= E_V[i][j - 1]) Q += 4096;
				if (a + d - b >= P) Q += 2048;
				if (a + b - c >= P) Q += 1024;
				if (2*a - g >= P) Q += 512;
				if (2*b - e >= P) Q += 256;
				if (dh >= dv) Q += 128;
				if (d > P) Q += 64;
				if (c > P) Q += 32;
				if (b > P) Q += 16;
				if (a > P) Q += 8;

				if (delta >= 5 && delta < 15) Q +=1;
				else if (delta >= 15 && delta < 25) Q +=2;
				else if (delta >= 25 && delta < 42) Q +=3;
				else if (delta >= 42 && delta < 60) Q +=4;
				else if (delta >= 60 && delta < 85) Q +=5;
				else if (delta >= 85 && delta < 140) Q +=6;
				else if (delta >= 140) Q +=7;

				CC = ROUNDNUM(VV_Error[Q] / (float)VV_Counter[Q]);
				VV_Counter[Q] ++;

				KV = LOG(CC);
				E = decodeRice(KV);
				E_V[i][j] = E;

				VV_Error[Q] += E;
				if (VV_Counter[Q] >= 128) { VV_Counter[Q] = 64; VV_Error[Q] /= 2; }

				INVERSE_TSGD(E);

				C = V_Error[Q] / V_Counter[Q];
				P += C;
				if (P > 255) P = 255; else if (P < -255) P = -255;

				if (V_Error[Q] < 0) E = -E;

				V[i][j] = P + E;
				EV = V[i][j] - EV;

				if (abs(E) < 24) {
					V_Counter[Q] ++;
					V_Error[Q] += EV;
				}

				if (V_Counter[Q] >= 512) { V_Counter[Q] = 256; V_Error[Q] /= 2; }

			}
        }

		delete[] vec;

		/////////////////////////////////////////////////////////
//		float YVal, UVal, VVal;
		uint8_t R, G, B;

		counter = headerSize;

		if (colorSpaceState) {
			for (int i = 0; i < height; i++) {
				for (int j = 0; j < width; j++) {

					R = Y[i][j];
					B = U[i][j];
					G = (R - V[i][j]);

					bufferOut[counter++] = R;
					bufferOut[counter++] = G;
					bufferOut[counter++] = B;
					//cout << (int)B << " ";
				}
				//cout << endl;
			}
		}
		else {
			for (int i = 0; i < height; i++) {
				for (int j = 0; j < width; j++) {

					G = Y[i][j] - (int)( (U[i][j] + V[i][j]) / 4.0 + 256. ) - 256; // floor
					//(32768 - (int)(32768. - (UVal + VVal) / 4); // ceil
					R = U[i][j] + G;
					B = V[i][j] + G;

					bufferOut[counter++] = R;
					bufferOut[counter++] = G;
					bufferOut[counter++] = B;
					//cout << (int)B << " ";
				}
				//cout << endl;
			}
		}

		// Deallocate memory by deleting
		for(int i = 0; i < height; ++i) { delete [] Y[i]; delete [] U[i]; delete [] V[i]; }
		delete [] Y; delete [] U; delete [] V;

		for(int i = 0; i < height; ++i) { delete [] E_Y[i]; delete [] E_U[i]; delete [] E_V[i]; }
		delete [] E_Y; delete [] E_U; delete [] E_V;

		/////////////////////////////////////////////////////////
		ofstream fileOut(fileOutputList.at(k), ios::out | ios::binary);
		fileOut.write(bufferOut, newFileSize);
		delete[] bufferOut;
		fileOut.close();
		/////////////////////////////////////////////////////////

		cout << newFileSize << " bytes" << endl;
		generalTotalSize += newFileSize;

//		time = static_cast<double>(clock() - startTime) / CLOCKS_PER_SEC;
//		cout << time << " seconds" << endl;

	} // batch proccess

	time = static_cast<double>(clock() - startTime) / CLOCKS_PER_SEC;
	cout << "-----------" << endl;
	cout << "Total Time: " << time << " seconds" << endl;
	cout << "Total Size: " << generalTotalSize << " bytes" << endl;

	return 0;
}
