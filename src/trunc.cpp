

#include <vector>
#include <string>
#include <cstddef>
#include <memory>
#include <iostream>
#include <fstream>

int main(int argc, char* argv[])
{

	bool verbose = false;

	int tsz = 0;

	for (int i=1; i<argc; ++i)
	{
		std::string ss = argv[i];
		if (i==1) {
			tsz = std::stoi(ss);
			continue;
		}
		if (ss == "--verbose") {
			verbose = true;
			std::cerr << "set verbose to true\n"; 
		} else {
			auto fs = std::make_unique<std::ifstream>(ss, std::ios_base::binary);
			if (verbose) {
				std::cerr << "opened " << ss << std::endl;
			}
			if (!fs || !*fs) {
				std::cerr << "open " << ss << " failed " << std::endl;
				continue;
			}

			std::vector<char> file;
			while (true)
			{
				char buff[1024];

				if (!*fs) break;

				fs->read(buff, 1024);
				auto r = fs->gcount();

				if (r == 0) break;

				file.insert(file.end(), buff, buff+r);

			}

			auto fsz = file.size();

			if (fsz == 0) {
				std::cerr << "read failed, skipping " << ss << std::endl;
				continue;
			}

			if (fsz <= tsz) {
				std::cerr << "file " << ss << " to small, skipping " << std::endl;
				continue;
			}

			fs->close();
			fs.release();

			file.erase(file.begin(), file.begin()+tsz);
			auto ofs = std::make_unique<std::ofstream>(ss, std::ios_base::trunc | std::ios_base::binary);

			ofs->write( file.data(), file.size() );
			ofs->close();
			ofs.release();

		}
	}

}

