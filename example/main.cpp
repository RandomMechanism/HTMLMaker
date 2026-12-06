#include "htmlmaker.h"
#include <iostream>
#include <windows.h>

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    Document* doc = new Document();
    doc->setTitle("你好，世界！");
    HtmlElement meta("meta", *doc->head());
    meta.addAttribute("charset", "UTF-8");
    HtmlElement title1("h1", "使用C++ HTML生成器生成的网站。", *doc->body());
    HtmlElement div1("div", *doc->body());
    HtmlElement p1("p", "这是一个段落。", div1);
    HtmlElement input("input", p1);
    input.addAttribute("type", "text")
    .addAttribute("placeholder", "请输入文本。");
    HtmlElement div2("div", "这个元素包含样式。", div1);
    HtmlElement link1("a", "我 的 世 界 维 基", div2);
    div2.addAttribute("style","background: yellow;")
    .addContent("喵喵喵？");
    link1.addAttribute("href", "https://zh.minecraft.wiki");
    std::cout << doc->toString() << std::endl;
    
    delete doc;
    
    return 0;
}