#pragma once

#include <string_view>
#include <cstddef>

class FileReader{
public:
    explicit FileReader(std::string_view t_fileName);
	~FileReader();

    std::string_view readLine();
    bool endOfFile() const;
private:
	std::string_view file;
	std::size_t pos;
};