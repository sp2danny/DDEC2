
#include <vector>
#include <string>
#include <cstddef>
#include <memory>
#include <iostream>
#include <fstream>

int main(int argc, char* argv[])
{
	std::vector<char> cis;
	std::vector<std::unique_ptr<std::ifstream>> in;

	bool verbose = false;

	for (int i=1; i<argc; ++i)
	{
		std::string ss = argv[i];
		if (ss == "--verbose") {
			verbose = true;
			std::cerr << "set verbose to true\n"; 
		} else {
			auto fs = std::make_unique<std::ifstream>(ss, std::ios_base::binary);
			if (verbose) {
				std::cerr << "opened " << ss << std::endl;
			}
			if (!fs)
				std::cerr << "open " << ss << " failed " << std::endl;
			if (!*fs)
				std::cerr << "open " << ss << " failed " << std::endl;
			in.push_back(std::move(fs));
		}
	}

	int n = (int)in.size();

	if (n<2) {
		std::cerr << "to few files \n";
		return -1;
	}

	while (true)
	{
		char c, a;
		bool err = false;
		for (int i=0; i<n; ++i)
		{

			//if (!*in[i]) break;

			std::istream& ins = *in[i];

			ins.read( &c, 1);

			auto r = ins.gcount();

			if (r != 1) { 
				err=true; 
				if (verbose)
					std::cerr << " failure reason: read \n";
				break; 
			}

			if (i==0) {
				a = c;
				continue;
			}
			else
				if (a==c)
					continue;

			if (verbose)
				std::cerr << " failure reason: compare \n";

			err = true;
			break;
		}
		if (err) break;
		cis.push_back(a);
	}

	std::cout.write( cis.data(), cis.size() );

	if (verbose)
		std::cerr << in.size() << " files, " << cis.size() << " common \n";

}

