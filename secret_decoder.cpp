#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <cmath>
#include <algorithm>
#include <sstream>

using namespace std;

struct Point {
    int x;
    long long y;
    
    Point(int x_val, long long y_val) : x(x_val), y(y_val) {}
};

class ShamirSecretSharing {
private:
    // Function to convert a character to its numeric value in given base
    int charToNum(char c) {
        if (c >= '0' && c <= '9') {
            return c - '0';
        } else if (c >= 'a' && c <= 'z') {
            return c - 'a' + 10;
        } else if (c >= 'A' && c <= 'Z') {
            return c - 'A' + 10;
        }
        return 0;
    }
    
public:
    // Function to decode a value from any base to decimal
    long long decodeValue(const string& value, int base) {
        long long result = 0;
        long long power = 1;
        
        // Process from right to left
        for (int i = value.length() - 1; i >= 0; i--) {
            int digit = charToNum(value[i]);
            if (digit >= base) {
                cout << "Error: Invalid digit " << digit << " for base " << base << endl;
                return 0;
            }
            result += digit * power;
            power *= base;
        }
        
        return result;
    }
    
    // Lagrange interpolation to find the constant term (secret)
    long long lagrangeInterpolation(const vector<Point>& points) {
        int k = points.size();
        double secret = 0.0;
        
        for (int i = 0; i < k; i++) {
            int xi = points[i].x;
            long long yi = points[i].y;
            
            // Calculate Lagrange basis polynomial Li(0)
            double li = 1.0;
            for (int j = 0; j < k; j++) {
                if (i != j) {
                    int xj = points[j].x;
                    li *= (double)(0 - xj) / (double)(xi - xj);
                }
            }
            
            secret += yi * li;
        }
        
        return (long long)round(secret);
    }
    
    // Parse a simple JSON-like string (custom parser for this specific format)
    map<string, string> parseJson(const string& json) {
        map<string, string> result;
        
        // Find keys section
        size_t keysStart = json.find("\"keys\"");
        if (keysStart != string::npos) {
            // Extract n value
            size_t nPos = json.find("\"n\":", keysStart);
            if (nPos != string::npos) {
                size_t nStart = json.find(':', nPos) + 1;
                size_t nEnd = json.find(',', nStart);
                if (nEnd == string::npos) nEnd = json.find('}', nStart);
                string nStr = json.substr(nStart, nEnd - nStart);
                // Remove whitespace
                nStr.erase(remove_if(nStr.begin(), nStr.end(), ::isspace), nStr.end());
                result["n"] = nStr;
            }
            
            // Extract k value
            size_t kPos = json.find("\"k\":", keysStart);
            if (kPos != string::npos) {
                size_t kStart = json.find(':', kPos) + 1;
                size_t kEnd = json.find('}', kStart);
                string kStr = json.substr(kStart, kEnd - kStart);
                // Remove whitespace
                kStr.erase(remove_if(kStr.begin(), kStr.end(), ::isspace), kStr.end());
                result["k"] = kStr;
            }
        }
        for (int i = 1; i <= 20; i++) {
            string key = "\"" + to_string(i) + "\"";
            size_t keyPos = json.find(key + ":");
            if (keyPos == string::npos) continue;
            size_t braceStart = json.find('{', keyPos);
            if (braceStart == string::npos) continue;
            int braceCount = 0;
            size_t braceEnd = braceStart;
            for (size_t pos = braceStart; pos < json.length(); pos++) {
                if (json[pos] == '{') braceCount++;
                if (json[pos] == '}') {
                    braceCount--;
                    if (braceCount == 0) {
                        braceEnd = pos;
                        break;
                    }
                }
            }
            
            string entry = json.substr(braceStart, braceEnd - braceStart + 1);
            size_t basePos = entry.find("\"base\":");
            if (basePos != string::npos) {
                size_t baseStart = entry.find('\"', basePos + 7) + 1;
                size_t baseEnd = entry.find('\"', baseStart);
                result[to_string(i) + "_base"] = entry.substr(baseStart, baseEnd - baseStart);
            }
            size_t valuePos = entry.find("\"value\":");
            if (valuePos != string::npos) {
                size_t valueStart = entry.find('\"', valuePos + 8) + 1;
                size_t valueEnd = entry.find('\"', valueStart);
                result[to_string(i) + "_value"] = entry.substr(valueStart, valueEnd - valueStart);
            }
        }
        
        return result;
    }
    long long processTestCase(const string& jsonData) {
        map<string, string> data = parseJson(jsonData);
        
        int n = stoi(data["n"]);
        int k = stoi(data["k"]);
        vector<Point> points;
        
        for (int i = 1; i <= n; i++) {
            string baseKey = to_string(i) + "_base";
            string valueKey = to_string(i) + "_value";
            
            if (data.find(baseKey) != data.end() && data.find(valueKey) != data.end()) {
                int base = stoi(data[baseKey]);
                string encodedValue = data[valueKey];
                
                long long decodedY = decodeValue(encodedValue, base);
                points.push_back(Point(i, decodedY));
            }
        }
        vector<Point> selectedPoints(points.begin(), points.begin() + k);
        long long secret = lagrangeInterpolation(selectedPoints);
        
        return secret;
    }
};
string readJsonFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Could not open file " << filename << endl;
        return "";
    }
    
    string jsonData((istreambuf_iterator<char>(file)),
                     istreambuf_iterator<char>());
    file.close();
    
    return jsonData;
}

int main() {
    ShamirSecretSharing decoder;
    string testcase1Data = readJsonFromFile("testcase1.json");
    if (!testcase1Data.empty()) {
        long long secret1 = decoder.processTestCase(testcase1Data);
        cout << secret1 << endl;
    }
    string testcase2Data = readJsonFromFile("testcase2.json");
    if (!testcase2Data.empty()) {
        long long secret2 = decoder.processTestCase(testcase2Data);
        cout << secret2 << endl;
    }
    
    return 0;
}

// Alternative: Process multiple files with command line arguments
/*
int main(int argc, char* argv[]) {
    ShamirSecretSharing decoder;
    
    if (argc < 2) {
        cout << "Usage: " << argv[0] << " <json_file1> <json_file2> ..." << endl;
        cout << "Or just run without arguments to use testcase1.json and testcase2.json" << endl;
        return 1;
    }
    
    for (int i = 1; i < argc; i++) {
        cout << "=== PROCESSING " << argv[i] << " ===" << endl;
        string jsonData = readJsonFromFile(argv[i]);
        if (!jsonData.empty()) {
            long long secret = decoder.processTestCase(jsonData);
            cout << "Final Secret from " << argv[i] << ": " << secret << endl;
        }
        if (i < argc - 1) cout << "\n" << string(50, '=') << "\n" << endl;
    }
    
    return 0;
}
*/