#include "FileHandler.hpp"

#include <fcntl.h>
#include <print>
#include <string_view>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

FileReader::FileReader(const std::string_view t_fileName): file{}, pos{} {
	const auto int fd = open(t_fileName.data(), O_RDONLY);

    struct stat st{};
    fstat(fd, &st);
    const auto size = static_cast<std::size_t>(st.st_size);

    const auto ptr = static_cast<char*>(mmap(nullptr, size, PROT_READ, MAP_PRIVATE, fd, 0));
    close(fd);

	file = {ptr, size};
}

FileReader::~FileReader() {
	munmap((void*)(file.data()), file.size());
}

std::string_view FileReader::readLine() {
	const auto newLineIndex = file.find('\n', pos);
	const auto endOfLineIndex= newLineIndex == std::string_view::npos ? file.size() : newLineIndex;

	const auto line = file.substr(pos, endOfLineIndex - pos);
	pos = newLineIndex + 1;

	return line;
}

bool FileReader::endOfFile() const {
	return file.size() == pos;
}
