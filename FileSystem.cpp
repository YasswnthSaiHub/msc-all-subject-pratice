#include "FileSystem.h"
#include <functional>

Node::Node(const string& name, bool isDir, Node* parent, Node* leftmostChild, Node* rightSibling) {
	name_ = name;
	isDir_ = isDir;
	parent_ = parent;
	leftmostChild_ = leftmostChild;
	rightSibling_ = rightSibling;
}

Node::~Node() {
	// Delete all children recursively
	Node* child = leftmostChild_;
	while (child != nullptr) {
		Node* next = child->rightSibling_;
		delete child;
		child = next;
	}
}

Node* Node::leftSibling() const {
	if (parent_ == nullptr) return nullptr;
	
	Node* leftmost = parent_->leftmostChild_;
	if (leftmost == this) return nullptr; // This is the leftmost child
	
	// Traverse from leftmost child to find the one before this
	Node* prev = nullptr;
	Node* current = leftmost;
	while (current != nullptr && current != this) {
		prev = current;
		current = current->rightSibling_;
	}
	
	return prev;
}

FileSystem::FileSystem() {
	root_ = new Node("", true);
	curr_ = root_;
}

// DO NOT CHANGE
FileSystem::FileSystem(const string& testinput) {

	curr_ = root_ = new Node("", true);

	if (testinput == "1") {
		Node* e   = new Node("e"      , true , root_);
		Node* d   = new Node("d.txt"  , false, root_, nullptr, e);
		Node* c   = new Node("c.txt"  , false, root_, nullptr, d);
		Node* b   = new Node("b"      , true , root_, nullptr, c);
		Node* a   = new Node("a.txt"  , false, root_, nullptr, b);
		Node* ee  = new Node("ee.txt" , false, e);
		Node* bb2 = new Node("bb2"    , true , b);
		Node* bb1 = new Node("bb1"    , true , b, nullptr, bb2);
		Node* bbb = new Node("bbb.txt", false, bb1);
		root_->leftmostChild_ = a;
		b->leftmostChild_ = bb1;
		bb1->leftmostChild_ = bbb;
		e->leftmostChild_ = ee;
	}
	else if (testinput == "2") {
		Node* h = new Node("h"    , true , root_);
		Node* g = new Node("g.txt", false, root_, nullptr, h);
		Node* f = new Node("f"    , true , root_, nullptr, g);
		Node* e = new Node("e.txt", false, root_, nullptr, f);
		Node* d = new Node("d"    , true , root_, nullptr, e);
		Node* c = new Node("c.txt", false, root_, nullptr, d);
		Node* b = new Node("b"    , true , root_, nullptr, c);
		Node* a = new Node("a.txt", false, root_, nullptr, b);
		root_->leftmostChild_ = a;
	}
	else if (testinput == "3") {
		Node* c0 = new Node("c0", true, root_);
		Node* b0 = new Node("b0", true, root_, nullptr, c0);
		Node* a0 = new Node("a0", true, root_, nullptr, b0);
		Node* c1 = new Node("c1", true, a0);
		Node* b1 = new Node("b1", true, a0, nullptr, c1);
		Node* a1 = new Node("a1", true, a0, nullptr, b1);
		Node* c2 = new Node("c2", true, b0);
		Node* b2 = new Node("b2", true, b0, nullptr, c2);
		Node* a2 = new Node("a2", true, b0, nullptr, b2);
		Node* c3 = new Node("c3", true, c0);
		Node* b3 = new Node("b3", true, c0, nullptr, c3);
		Node* a3 = new Node("a3", true, c0, nullptr, b3);
		Node* c4 = new Node("c4", true, a1);
		Node* b4 = new Node("b4", true, a1, nullptr, c4);
		Node* a4 = new Node("a4", true, a1, nullptr, b4);
		root_->leftmostChild_ = a0;
		a0->leftmostChild_ = a1;
		b0->leftmostChild_ = a2;
		c0->leftmostChild_ = a3;
		a1->leftmostChild_ = a4;
	}
}

FileSystem::~FileSystem() {
	delete root_;
}

// Helper function to check if path is absolute
bool FileSystem::isAbsolutePath(const string& path) const {
	return !path.empty() && path[0] == '/';
}

// Helper function to get last component of path
string FileSystem::getLastComponent(const string& path) const {
	if (path.empty()) return "";
	
	size_t lastSlash = path.find_last_of('/');
	if (lastSlash == string::npos) {
		return path;
	}
	if (lastSlash == path.length() - 1) {
		// Path ends with /, find previous slash
		size_t prevSlash = path.find_last_of('/', lastSlash - 1);
		if (prevSlash == string::npos) {
			return path.substr(0, lastSlash);
		}
		return path.substr(prevSlash + 1, lastSlash - prevSlash - 1);
	}
	return path.substr(lastSlash + 1);
}

// Helper function to get parent path
string FileSystem::getParentPath(const string& path) const {
	if (path.empty() || path == "/") return "/";
	
	size_t lastSlash = path.find_last_of('/');
	if (lastSlash == 0) return "/";
	if (lastSlash == string::npos) return "."; // Simple name, parent is current directory
	
	return path.substr(0, lastSlash);
}

// Helper function to resolve path from a starting node
Node* FileSystem::resolvePathFrom(Node* start, const string& path, bool mustBeDir) const {
	if (path.empty()) return nullptr;
	
	Node* current = start;
	
	// Handle absolute paths
	if (isAbsolutePath(path)) {
		current = root_;
	}
	
	// Split path by '/'
	string remaining = path;
	if (isAbsolutePath(remaining)) {
		remaining = remaining.substr(1); // Remove leading '/'
	}
	
	// Handle empty path (just "/")
	if (remaining.empty()) {
		return current;
	}
	
	// Process each component
	size_t pos = 0;
	while (pos < remaining.length()) {
		size_t nextSlash = remaining.find('/', pos);
		string component;
		if (nextSlash == string::npos) {
			component = remaining.substr(pos);
			pos = remaining.length();
		} else {
			component = remaining.substr(pos, nextSlash - pos);
			pos = nextSlash + 1;
		}
		
		if (component.empty()) continue;
		
		if (component == "..") {
			if (current->parent_ == nullptr) {
				return nullptr; // Can't go above root
			}
			current = current->parent_;
		} else if (component != ".") {
			// Find child with matching name
			Node* child = current->leftmostChild_;
			bool found = false;
			while (child != nullptr) {
				if (child->name_ == component) {
					if (!child->isDir_ && (mustBeDir || pos < remaining.length())) {
						return nullptr; // Not a directory but we need to go deeper
					}
					current = child;
					found = true;
					break;
				}
				child = child->rightSibling_;
			}
			if (!found) {
				return nullptr; // Component not found
			}
		}
	}
	
	return current;
}

// Helper function to resolve path from current directory
Node* FileSystem::resolvePath(const string& path, bool mustBeDir) const {
	return resolvePathFrom(curr_, path, mustBeDir);
}

string FileSystem::cd(const string& path) {
	if (path == "..") {
		if (curr_->parent_ == nullptr) {
			return "invalid path";
		}
		curr_ = curr_->parent_;
		return "";
	}
	
	if (path == "/") {
		curr_ = root_;
		return "";
	}
	
	// Handle paths with slashes
	Node* target = resolvePath(path, true);
	if (target == nullptr || !target->isDir_) {
		return "invalid path";
	}
	
	curr_ = target;
	return "";
}

// This is done for you as an example
string FileSystem::ls() const {

	string res;

	Node* tmp = curr_->leftmostChild_;
	while(tmp != nullptr) {
		res += tmp->name_;
		if (tmp->isDir_) res += "/\n";
		else res += "\n";
		tmp = tmp->rightSibling_;
	}
	if (res != "") res.pop_back(); // remove extra \n

	return res;
}

string FileSystem::pwd() const {
	if (curr_ == root_) {
		return "/";
	}
	
	string path = "";
	Node* node = curr_;
	
	// Build path by following parent pointers
	while (node != nullptr && node != root_) {
		path = "/" + node->name_ + path;
		node = node->parent_;
	}
	
	return path;
}

string FileSystem::tree() const {
	string result = "";
	
	// Helper function to recursively build tree
	std::function<void(Node*, int, string&)> buildTree = [&buildTree](Node* node, int level, string& res) -> void {
		if (node == nullptr) return;
		
		// Add indentation
		for (int i = 0; i < level; i++) {
			res += " ";
		}
		
		// Add name
		res += node->name_;
		if (node->isDir_) {
			res += "/";
		}
		res += "\n";
		
		// Recursively process children
		Node* child = node->leftmostChild_;
		while (child != nullptr) {
			buildTree(child, level + 1, res);
			child = child->rightSibling_;
		}
	};
	
	buildTree(curr_, 0, result);
	
	// Remove trailing newline
	if (result != "" && result.back() == '\n') {
		result.pop_back();
	}
	
	return result;
}

string FileSystem::touch(const string& name) {
	// Handle paths with directories
	string parentPath = getParentPath(name);
	string fileName = getLastComponent(name);
	
	Node* targetDir = curr_;
	if (!parentPath.empty() && parentPath != "." && parentPath != "/") {
		targetDir = resolvePath(parentPath, true);
		if (targetDir == nullptr || !targetDir->isDir_) {
			return "invalid path";
		}
	} else if (parentPath == "/") {
		targetDir = root_;
	}
	
	// Check if file/directory already exists
	Node* child = targetDir->leftmostChild_;
	while (child != nullptr) {
		if (child->name_ == fileName) {
			return "file/directory already exists";
		}
		child = child->rightSibling_;
	}
	
	// Create new file node
	Node* newNode = new Node(fileName, false, targetDir);
	
	// Insert in alphabetical order
	if (targetDir->leftmostChild_ == nullptr) {
		// First child
		targetDir->leftmostChild_ = newNode;
	} else if (fileName < targetDir->leftmostChild_->name_) {
		// Insert at head
		newNode->rightSibling_ = targetDir->leftmostChild_;
		targetDir->leftmostChild_ = newNode;
	} else {
		// Find insertion point
		Node* prev = targetDir->leftmostChild_;
		Node* current = prev->rightSibling_;
		while (current != nullptr && fileName > current->name_) {
			prev = current;
			current = current->rightSibling_;
		}
		// Insert after prev
		newNode->rightSibling_ = prev->rightSibling_;
		prev->rightSibling_ = newNode;
	}
	
	return "";
}

string FileSystem::mkdir(const string& name) {
	// Handle paths with directories
	string parentPath = getParentPath(name);
	string dirName = getLastComponent(name);
	
	Node* targetDir = curr_;
	if (!parentPath.empty() && parentPath != "." && parentPath != "/") {
		targetDir = resolvePath(parentPath, true);
		if (targetDir == nullptr || !targetDir->isDir_) {
			return "invalid path";
		}
	} else if (parentPath == "/") {
		targetDir = root_;
	}
	
	// Check if file/directory already exists
	Node* child = targetDir->leftmostChild_;
	while (child != nullptr) {
		if (child->name_ == dirName) {
			return "file/directory already exists";
		}
		child = child->rightSibling_;
	}
	
	// Create new directory node
	Node* newNode = new Node(dirName, true, targetDir);
	
	// Insert in alphabetical order
	if (targetDir->leftmostChild_ == nullptr) {
		// First child
		targetDir->leftmostChild_ = newNode;
	} else if (dirName < targetDir->leftmostChild_->name_) {
		// Insert at head
		newNode->rightSibling_ = targetDir->leftmostChild_;
		targetDir->leftmostChild_ = newNode;
	} else {
		// Find insertion point
		Node* prev = targetDir->leftmostChild_;
		Node* current = prev->rightSibling_;
		while (current != nullptr && dirName > current->name_) {
			prev = current;
			current = current->rightSibling_;
		}
		// Insert after prev
		newNode->rightSibling_ = prev->rightSibling_;
		prev->rightSibling_ = newNode;
	}
	
	return "";
}

string FileSystem::rm(const string& name) {
	// Handle paths with directories
	string parentPath = getParentPath(name);
	string fileName = getLastComponent(name);
	
	Node* targetDir = curr_;
	if (!parentPath.empty() && parentPath != "." && parentPath != "/") {
		targetDir = resolvePath(parentPath, true);
		if (targetDir == nullptr || !targetDir->isDir_) {
			return "invalid path";
		}
	} else if (parentPath == "/") {
		targetDir = root_;
	}
	
	// Find the node to remove
	Node* prev = nullptr;
	Node* current = targetDir->leftmostChild_;
	
	while (current != nullptr) {
		if (current->name_ == fileName) {
			if (current->isDir_) {
				return "not a file";
			}
			// Remove from linked list
			if (prev == nullptr) {
				// Removing first child
				targetDir->leftmostChild_ = current->rightSibling_;
			} else {
				prev->rightSibling_ = current->rightSibling_;
			}
			// Disconnect before deleting
			current->rightSibling_ = nullptr;
			delete current;
			return "";
		}
		prev = current;
		current = current->rightSibling_;
	}
	
	return "file not found";
}

string FileSystem::rmdir(const string& name) {
	// Handle special case: removing root
	if (name == "/") {
		return "cannot remove root directory";
	}
	
	// Handle paths with directories
	string parentPath = getParentPath(name);
	string dirName = getLastComponent(name);
	
	Node* targetDir = curr_;
	if (!parentPath.empty() && parentPath != "." && parentPath != "/") {
		targetDir = resolvePath(parentPath, true);
		if (targetDir == nullptr || !targetDir->isDir_) {
			return "invalid path";
		}
	} else if (parentPath == "/") {
		targetDir = root_;
	}
	
	// Find the node to remove
	Node* prev = nullptr;
	Node* current = targetDir->leftmostChild_;
	
	while (current != nullptr) {
		if (current->name_ == dirName) {
			if (!current->isDir_) {
				return "not a directory";
			}
			// Check if directory is empty
			if (current->leftmostChild_ != nullptr) {
				return "directory not empty";
			}
			// Remove from linked list
			if (prev == nullptr) {
				// Removing first child
				targetDir->leftmostChild_ = current->rightSibling_;
			} else {
				prev->rightSibling_ = current->rightSibling_;
			}
			// Disconnect before deleting
			current->rightSibling_ = nullptr;
			delete current;
			return "";
		}
		prev = current;
		current = current->rightSibling_;
	}
	
	return "directory not found";
}

string FileSystem::mv(const string& src, const string& dest) {
	// Handle special case: moving root
	if (src == "/" || (isAbsolutePath(src) && getLastComponent(src).empty())) {
		return "cannot move or rename root directory";
	}
	
	// Handle ".." as source
	Node* srcNode = nullptr;
	Node* srcPrev = nullptr;
	Node* srcParentDir = nullptr;
	
	if (src == "..") {
		if (curr_->parent_ == nullptr) {
			return "cannot move or rename root directory";
		}
		srcNode = curr_->parent_;
		srcParentDir = srcNode->parent_;
		// Find srcPrev
		if (srcParentDir != nullptr) {
			Node* current = srcParentDir->leftmostChild_;
			while (current != nullptr) {
				if (current == srcNode) {
					break;
				}
				srcPrev = current;
				current = current->rightSibling_;
			}
		}
	} else {
		// Resolve src path
		string srcParentPath = getParentPath(src);
		string srcName = getLastComponent(src);
		
		srcParentDir = curr_;
		if (!srcParentPath.empty() && srcParentPath != "." && srcParentPath != "/") {
			srcParentDir = resolvePath(srcParentPath, true);
			if (srcParentDir == nullptr || !srcParentDir->isDir_) {
				return "source does not exist";
			}
		} else if (srcParentPath == "/") {
			srcParentDir = root_;
		}
		
		// Find src node
		Node* current = srcParentDir->leftmostChild_;
		
		while (current != nullptr) {
			if (current->name_ == srcName) {
				srcNode = current;
				break;
			}
			srcPrev = current;
			current = current->rightSibling_;
		}
		
		if (srcNode == nullptr) {
			return "source does not exist";
		}
	}
	
	// Check if trying to move root
	if (srcNode == root_) {
		return "cannot move or rename root directory";
	}
	
	// Check if src and dest are the same
	if (src == dest) {
		return "source and destination are the same";
	}
	
	// Helper function to find a node by name in current directory
	auto findNode = [](Node* parent, const string& name) -> Node* {
		Node* child = parent->leftmostChild_;
		while (child != nullptr) {
			if (child->name_ == name) {
				return child;
			}
			child = child->rightSibling_;
		}
		return nullptr;
	};
	
	// Helper function to remove node from its parent's children list
	auto removeFromParent = [](Node* parent, Node* node, Node* prev) -> void {
		if (prev == nullptr) {
			parent->leftmostChild_ = node->rightSibling_;
		} else {
			prev->rightSibling_ = node->rightSibling_;
		}
		node->rightSibling_ = nullptr;
	};
	
	// Helper function to insert node in alphabetical order
	auto insertInOrder = [](Node* parent, Node* newNode) -> void {
		if (parent->leftmostChild_ == nullptr) {
			parent->leftmostChild_ = newNode;
		} else if (newNode->name_ < parent->leftmostChild_->name_) {
			newNode->rightSibling_ = parent->leftmostChild_;
			parent->leftmostChild_ = newNode;
		} else {
			Node* prev = parent->leftmostChild_;
			Node* curr = prev->rightSibling_;
			while (curr != nullptr && newNode->name_ > curr->name_) {
				prev = curr;
				curr = curr->rightSibling_;
			}
			newNode->rightSibling_ = prev->rightSibling_;
			prev->rightSibling_ = newNode;
		}
	};
	
	// Check if trying to move into a subdirectory of itself
	auto isAncestor = [](Node* ancestor, Node* node) -> bool {
		Node* current = node;
		while (current != nullptr) {
			if (current == ancestor) {
				return true;
			}
			current = current->parent_;
		}
		return false;
	};
	
	// Check if current directory is inside source
	if (isAncestor(srcNode, curr_)) {
		return "cannot move or rename while current directory is inside source";
	}
	
	// Resolve destination path
	string destParentPath = getParentPath(dest);
	string destName = getLastComponent(dest);
	
	Node* destParentDir = curr_;
	if (dest == "/") {
		destParentDir = root_;
		destName = srcNode->name_; // Keep original name when moving to root
	} else if (!destParentPath.empty() && destParentPath != "." && destParentPath != "/") {
		destParentDir = resolvePath(destParentPath, true);
		if (destParentDir == nullptr || !destParentDir->isDir_) {
			return "invalid path";
		}
	} else if (destParentPath == "/") {
		destParentDir = root_;
	}
	
	// Check if trying to move into a subdirectory of itself
	if (destParentDir != nullptr && isAncestor(srcNode, destParentDir)) {
		return "cannot move source into a subdirectory of itself";
	}
	
	// Check if dest is ".."
	if (dest == "..") {
		if (curr_->parent_ == nullptr) {
			return "invalid path";
		}
		destParentDir = curr_->parent_;
		destName = srcNode->name_;
		
		// Check if destination already has a file/directory with same name
		if (findNode(destParentDir, destName) != nullptr) {
			return "destination already has file/directory of same name";
		}
	}
	
	// Check if destination already exists
	Node* destNode = findNode(destParentDir, destName);
	
	if (destNode != nullptr) {
		// dest exists
		if (destNode->isDir_) {
			// Case 1: dest is an existing directory
			// Check if dest already contains src name
			if (findNode(destNode, srcNode->name_) != nullptr) {
				return "destination already has file/directory of same name";
			}
			
			// Remove src from its parent
			removeFromParent(srcParentDir, srcNode, srcPrev);
			
			// Update parent
			srcNode->parent_ = destNode;
			
			// Insert in alphabetical order in dest
			insertInOrder(destNode, srcNode);
			
			return "";
		} else {
			// dest is a file
			if (srcNode->isDir_) {
				return "source is a directory but destination is an existing file";
			} else {
				return "destination already has file of same name";
			}
		}
	} else {
		// Case 2: dest does not exist - rename/move src to dest
		// Remove src from its parent
		removeFromParent(srcParentDir, srcNode, srcPrev);
		
		// Change name and parent
		srcNode->name_ = destName;
		srcNode->parent_ = destParentDir;
		
		// Re-insert in alphabetical order in new parent
		insertInOrder(destParentDir, srcNode);
		
		return "";
	}
}