//
// convert_burcat.cpp
//
// It reads file BURCAT.THR.txt file and converts it to JANAF format
// which is used by code_saturne.
//

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main()
{
    //
    // Open the BURCAT.THR.txt file for reading.
    //
    std::ifstream infile("data/BURCAT.THR.txt");
    if (!infile)
    {
        std::cerr << "Error: Could not open data/BURCAT.THR.txt" << std::endl;
        return 1;
    }
    //
    // Open the output JANAF file for writing.
    //
    std::ofstream outfile("data/BURCAT.JANAF.txt");
    if (!outfile)
    {
        std::cerr << "Error: Could not create data/BURCAT.JANAF.txt" << std::endl;
        return 1;
    }
    //
    // Read the BURCAT file line by line and convert to the JANAF format
    // suitable for code_saturne.
    //
    std::string line;
    std::vector<std::string> block;
    //
    // Write the initial JANAF file header which code_saturne uses.
    //
    outfile << "thermo" << std::endl;
    outfile << "   300.000  1000.000  5000.000" << std::endl;
    //
    // Reading and writing loop.
    //
    while (std::getline(infile, line))
    {
        //
        // Look for the start of a thermodynamic data block (ends with " 1")
        //
        if (line.size() > 2 && line.substr(line.size() - 2) == " 1" &&
            line.find(" ") != std::string::npos)
        {
            //
            // Tokenise the line string
            //
            std::istringstream iss(line);
            std::vector<std::string> tokens;
            std::string token;
            while (iss >> token)
            {
                tokens.push_back(token);
            }
            //
            // Create a string by removing the 3 last tokens
            //
            std::string species_data;
            if (tokens.size() > 3)
            {
                for (size_t i = 0; i < tokens.size() - 3; ++i)
                {
                    if (i == 1)
                        species_data += "               ";
                    else if (i > 0)
                        species_data += "  ";

                    species_data += tokens[i];
                }
            }
            block.clear();
            block.push_back(species_data);
            //
            // Read next 2 lines which contain 5 coefficients each.
            //
            for (int i = 0; i < 2; ++i)
            {
                if (std::getline(infile, line))
                {
                    block.push_back(line.substr(0, line.size() - 2));
                }
                else
                {
                    break;
                }
            }
            //
            // The third line contains 4 coefficients and extra data we do not need.
            //
            if (std::getline(infile, line))
            {
                std::string coeffs;
                //
                // Tokenise the line string
                //
                std::istringstream iss(line);
                std::vector<std::string> tokens;
                std::string token;
                while (iss >> token)
                {
                    tokens.push_back(token);
                }
                if (tokens.size() > 2)
                {
                    for (size_t i = 0; i < tokens.size() - 2; ++i)
                    {
                        if (i > 0)
                            coeffs += " ";
                        coeffs += tokens[i];
                    }
                }

                block.push_back(coeffs);
            }
            //
            // Write the block to the output file.
            //
            for (const auto& bline : block)
            {
                outfile << bline << std::endl;
            }
        }
    }
    //
    // Write the end of the JANAF file.
    //
    outfile << "END                        0.   0.   0.   0.       .000      .000"
            << std::endl;
    outfile << "LAST" << std::endl;
    //
    // Close files.
    //
    infile.close();
    outfile.close();

    std::cout << "Conversion to JANAF format complete. Output: data/BURCAT.JANAF.txt"
              << std::endl;
    return 0;
}
