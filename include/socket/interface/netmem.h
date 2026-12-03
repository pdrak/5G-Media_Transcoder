#pragma once
#include <memory>
#include <vector>
namespace netcore
{	
	using netmem = std::vector<char>;
	using netmem_ptr = std::shared_ptr<netmem>;
	using cnetmem = const std::vector<char>;	
	using cnetmem_ptr = std::shared_ptr<cnetmem>;
	using netmem_block = std::vector<cnetmem_ptr>;
	using cnetmem_block = const netmem_block;
	using cnetmem_block_ptr = std::shared_ptr<cnetmem_block>;
}