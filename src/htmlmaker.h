#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#include <map>
using namespace std;

class Node;

class TextNode;

class HtmlElement;

class Document;

enum NodeType {
    TEXT_NODE,
    HTML_ELEMENT
};

class Node {
    public:
        virtual NodeType getType () = 0;
        virtual string toString() = 0;
        virtual ~Node() = default;
};

class TextNode: public Node {
    public:
        string content;
        TextNode(string content) {
            this->content = content;
        }
        NodeType getType () override {
            return TEXT_NODE;
        }
        string toString() override {
            return this->content;
        }
};

const string SINGLE_TAGS[] = {"area", "base", "br", "col", "embed", "hr", "img", "input", "link", "meta", "param", "source", "track", "wbr"};
const int INDENT_SIZE = 4;

class HtmlElement: public Node
{
private:

    map<string, string> attributes;
    HtmlElement *father = nullptr;

public:
    string type;
    vector<Node*> children;

    HtmlElement(string type, string content)
    {
        this->type = type;
        this->children.push_back(new TextNode(content));
    }
    HtmlElement(string type, string content, HtmlElement &father)
    {
        this->type = type;
        this->children.push_back(new TextNode(content));
        this->father = &father;
        father.children.push_back(this);
    }
    HtmlElement(string type)
    {
        this->type = type;
    }
    HtmlElement(string type, HtmlElement &father)
    {
        this->type = type;
        this->father = &father;
        father.children.push_back(this);
    }
    ~HtmlElement()
    {
        for (auto &child : children)
        {
            delete child;
        }
    }
    NodeType getType () override {
        return HTML_ELEMENT;
    }
    HtmlElement &addAttribute(string key, string value)
    {
        attributes[key] = value;
        return *this;
    }
    HtmlElement &addAttribute(string key)
    {
        attributes[key] = "";
        return *this;
    }
    HtmlElement &addContent(string content)
    {
        this->children.push_back(new TextNode(content));
        return *this;
    }
    HtmlElement &clearContent()
    {
        this->children.clear();
        return *this;
    }
    HtmlElement &addChild(HtmlElement &child)
    {
        if (&child != this && &child != this->father && count(this->children.begin(), this->children.end(), &child) == 0)
        {
            HtmlElement *tmp = this->father;
            while (tmp->father != nullptr && tmp->father != &child)
            {
                tmp = tmp->father;
            }
            if (tmp->father == nullptr)
            {
                for (auto it = child.father->children.begin(); it != child.father->children.end(); ++it)
                {
                    if (*it == &child)
                    {
                        child.father->children.erase(it);
                        break;
                    }
                }
                child.father = this;
                this->children.push_back(&child);
            }
        }
        return *this;
    }
    HtmlElement &setFather(HtmlElement &father)
    {
        if (&father != this && count(this->children.begin(), this->children.end(), &father) == 0)
        {
            HtmlElement *tmpfather = this->father;
            for (auto it = father.children.begin(); it != father.children.end(); ++it)
            {
                if (*it == this)
                {
                    this->father->children.erase(it);
                    break;
                }
            }
            this->father = &father;
            HtmlElement *tmp = &father;
            while (tmp->father != nullptr && tmp->father != this)
            {
                tmp = tmp->father;
            }
            if (tmp->father == nullptr)
            {
                father.children.push_back(this);
            }
            else
            {
                this->father = tmpfather;
                tmpfather->children.push_back(this);
            }
        }
        return *this;
    }
    bool isEmpty()
    {
        return this->children.empty();
    }
    string toString() override {
        string result = "<" + this->type;
        for (auto &attribute : attributes)
        {
            result += " " + attribute.first;
            if (attribute.second != "")
            {
                result += "=\"" + attribute.second + "\"";
            }
        }
        if (isEmpty()) {
            if (count(begin(SINGLE_TAGS), end(SINGLE_TAGS), this->type) == 0) {
                // 非单标签，添加自闭合标签
                result += " />\n";
                return result;
            } else {
                // 单标签
                result += ">";
            }
        } else {
            result += ">\n";
            for (auto &child : children)
            {
                string childString = child->toString();
                string out;
                string pad(INDENT_SIZE, ' ');
                out.reserve(childString.size() + pad.size() * 8);

                out += pad;                          // 第一行
                for (size_t i = 0; i < childString.size(); ++i) {
                    out += childString[i];
                    if (childString[i] == '\n' && i + 1 < childString.size()) {  // 不在末尾空行加
                        out += pad;
                    }
                }
                result += out + "\n";
            }
            result += "</" + this->type + ">";
        }
        return result;
    }
};

class Document {
    public:
        HtmlElement *root;
        Document() {
            this->root = new HtmlElement("html");
            this->root->addChild(*new HtmlElement("head", *this->root));
            this->root->addChild(*new HtmlElement("body", *this->root));
        }
        ~Document() {
            delete this->root;
        }
        Document& setTitle(string title) {
            // Find the head element
            HtmlElement *head = nullptr;
            for (auto &child : root->children) {
                if (child->getType() == HTML_ELEMENT) {
                    HtmlElement *element = dynamic_cast<HtmlElement *>(child);
                    if (element->type == "head") {
                        head = element;
                        break;
                    }
                }
            }
            if (head == nullptr) {
                head = new HtmlElement("head", *root);
                root->addChild(*head);
            }
            // Check if a title element already exists
            for (auto &child : head->children) {
                if (child->getType() == HTML_ELEMENT) {
                    HtmlElement *element = dynamic_cast<HtmlElement *>(child);
                    if (element->type == "title") {
                        element->clearContent();
                        element->addContent(title);
                        return *this;
                    }
                }
            }
            head->addChild(*new HtmlElement("title", title, *head));
            return *this;
        }
        HtmlElement* body() {
            for (auto &child : root->children) {
                if (child->getType() == HTML_ELEMENT) {
                    HtmlElement *element = dynamic_cast<HtmlElement *>(child);
                    if (element->type == "body") {
                        return element;
                    }
                }
            }
            return nullptr;
        }
        HtmlElement* head() {
            for (auto &child : root->children) {
                if (child->getType() == HTML_ELEMENT) {
                    HtmlElement *element = dynamic_cast<HtmlElement *>(child);
                    if (element->type == "head") {
                        return element;
                    }
                }
            }
            return nullptr;
        }
        string toString() {
            return "<!DOCTYPE html>\n" + this->root->toString();
        }
};