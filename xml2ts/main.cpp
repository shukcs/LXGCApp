#include <cstring>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>
#include <list>
#include <map>
#include <functional>

#include "tinyxml.h"

// 一个 <context> 对应一个带 id 属性的节点
typedef struct _Translate
{
    std::string source;
    std::string translate;
    int location;
}Translate;

typedef std::map<std::string, std::vector<Translate> > Contexts;

template<typename T, typename Contianer = std::list<T> >
static bool IsContainsInList(const Contianer &ls, const T &e)
{
    for (const T &itr : ls)
    {
        if (itr == e)
            return true;
    }
    return false;
}

static std::vector<std::string> SplitString(const std::string &str, const std::string &sp, bool bSkipEmpty=false)
{
    std::vector<std::string> strLsRet;
    int nSizeSp = sp.size();
    if (!nSizeSp)
        return strLsRet;

    unsigned nPos = 0;
    while (nPos < str.size())
    {
        int nTmp = str.find(sp, nPos);
        std::string strTmp = str.substr(nPos, nTmp < 0 ? -1 : nTmp - nPos);
        if (strTmp.size() || !bSkipEmpty)
            strLsRet.push_back(strTmp);

        if (nTmp < int(nPos))
            break;
        nPos = nTmp + nSizeSp;
    }
    return strLsRet;
}

static std::string escaped(const std::string &text)
{
    std::string out;
    out.reserve(text.size());
    for (std::string::size_type i = 0; i < text.size(); ++i) {
        switch (text[i]) {
        case '&':  out += "&amp;"; break;
        case '<':  out += "&lt;"; break;
        case '>':  out += "&gt;"; break;
        case '"':  out += "&quot;"; break;
        default:   out += text[i]; break;
        }
    }
    return out;
}

static void ModifyTsNode(std::vector<Translate> &trans, const std::string &src, int row)
{
    for (auto &itr : trans)
    {
        if (itr.source == src)
        {
            itr.location = row;
            return;
        }
    }
    Translate itr;
    itr.source = src;
    itr.location = row;
    trans.push_back(itr);
}
// 收集节点及其所有子孙节点的 name/desc 属性
static void collectAttributes(const TiXmlElement *elem,
                              std::vector<Translate> *texts,
                              const std::vector<std::string> &tsAttribes)
{
    for (const TiXmlAttribute *attr = elem->FirstAttribute(); attr; attr = attr->Next()) {
        if (!attr->Name() || !IsContainsInList(tsAttribes, std::string(attr->Name())))
            continue;

        const std::string text = attr->Value() ? attr->Value() : "";
        if (text.empty())
            continue;

        ModifyTsNode(*texts, text, elem->Row());
    }

    for (const TiXmlElement *child = elem->FirstChildElement(); child; child = child->NextSiblingElement())
        collectAttributes(child, texts, tsAttribes);
}

// 遍历整棵树, 为每个带 id 属性的节点生成一个 context
static void collectContexts(const TiXmlElement *elem, Contexts &contexts, const std::vector<std::string> &tsAttribes, std::string &key, bool bText)
{
    for (; elem; elem = elem->NextSiblingElement()) {
        const char *id = elem->Attribute(key.c_str());
        if (id && *id) {
            collectAttributes(elem, &contexts[id], tsAttribes);
            if (contexts[id].empty())
                contexts.erase(id);

            if (bText)
            {
                for (auto e = elem->FirstChildElement(); e; e = e->NextSiblingElement())
                {
                    auto text = elem->GetText();
                    if (text && *text)
                        ModifyTsNode(contexts[id], text, e->Row());
                }
            }
            continue;
        }
        collectContexts(elem->FirstChildElement(), contexts, tsAttribes, key, bText);
    }
}

static void ParseContent(const TiXmlElement *elem, Contexts *contexts)
{
    if (!elem || !contexts)
        return;
    for (auto e = elem->FirstChildElement("context"); e; e = e->NextSiblingElement()) {
        //Context ctx;
        if (auto eName = e->FirstChildElement("name"))
        {
            auto txt = eName->GetText();
            if (!txt || !*txt)continue;
            for (auto eChil = e->FirstChildElement("message"); eChil; eChil = eChil->NextSiblingElement("message"))
            {
                auto itr = eChil->FirstChildElement("translation");
                auto tras = itr ? itr->GetText() : nullptr;
                if (!tras || !*tras)
                    continue;

                itr = eChil->FirstChildElement("source");
                auto tmp = itr ? itr->GetText() : nullptr;
                if (tmp && *tmp)
                {
                    auto &vct = (*contexts)[txt];
                    int idx = -1;
                    for (int i = 0; i < vct.size(); ++i)
                    {
                        if (vct[i].source == tmp)
                            idx = i;
                    }
                    if (idx < 0)
                    {
                        idx = vct.size();
                        vct.push_back(Translate());
                    }
                    vct[idx].source = tmp;
                    vct[idx].translate = tras;
                }
            }
        }
    }
}

static bool readFile(const std::string &path, std::string *data)
{
    std::ifstream in(path.c_str(), std::ios::binary);
    if (!in)
        return false;

    std::ostringstream buffer;
    buffer << in.rdbuf();
    *data = buffer.str();

    // 去掉 UTF-8 BOM
    if (data->size() >= 3
        && static_cast<unsigned char>((*data)[0]) == 0xEF
        && static_cast<unsigned char>((*data)[1]) == 0xBB
        && static_cast<unsigned char>((*data)[2]) == 0xBF)
        data->erase(0, 3);

    return true;
}

static bool writeTsFile(const std::string &path, const Contexts &contexts, const std::string &src)
{
    std::ofstream out(path.c_str(), std::ios::binary | std::ios::trunc);
    if (!out)
        return false;

    out << "<?xml version=\"1.0\" encoding=\"utf-8\"?>\n"
           "<!DOCTYPE TS>\n"
           "<TS version=\"2.1\" language=\"zh_CN\">\n";

    for (auto itr : contexts) {
        out << "<context>\n"
               "    <name>" << escaped(itr.first) << "</name>\n";
        for (std::vector<std::string>::size_type j = 0; j < itr.second.size(); ++j) {
            out << "    <message>\n";
            out << "        <location filename=\"" << src << "\" line=\"" << itr.second[j].location << "\" />\n";
            out << "        <source>" << escaped(itr.second[j].source) << "</source>\n";
            if (itr.second[j].translate.empty())
                out << "        <translation type=\"unfinished\"></translation>\n";
            else
                out << "        <translation type=\"unfinished\">"<< itr.second[j].translate << "</translation>\n";

            out << "    </message>\n";
        }
        out << "</context>\n";
    }

    out << "</TS>\n";
    return out.good();
}

static void printUsage(std::ostream &out)
{
    out << "用法: xml2ts -f <xml文件> -k <name|decs> -ts <*.ts> -c\n"
           "  读取 XML, 为每个带 id 属性的节点及其子节点的name/desc属性, 及每个节点的text生成翻译源,\n"
           "  输出 *.ts。\n";
}

int main(int argc, char *argv[])
{
    std::string inputPath;
    std::string keyAttr = "id";
    std::string outputPath = "xml.ts";
    std::vector<std::string> tsAttribes = {"name", "desc"};
    bool bText = false;
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "-f" || arg == "--file") {
            if (i + 1 >= argc) {
                std::cerr << "缺少 -f 的文件参数" << std::endl;
                printUsage(std::cerr);
                return 1;
            }
            inputPath = argv[++i];
        } else if (arg == "-h" || arg == "--help") {
            printUsage(std::cout);
            return 0;
        }
        else if (arg == "-ts") {
            if (i + 1 >= argc)
            {
                printUsage(std::cout);
                return 0;
            }
            outputPath = argv[++i];
        }
        else if (arg == "-k" || arg == "--key") {
            if (i + 1 >= argc)
            {
                printUsage(std::cout);
                return 0;
            }
            keyAttr = argv[++i];
        }
        else if (arg == "-tr" || arg == "--translate") {
            if (i + 1 >= argc)
            {
                printUsage(std::cout);
                return 0;
            }
            tsAttribes = SplitString(argv[++i], "|", true);
        }
        else if (arg == "-c" || arg == "-C") {
            bText = true;
        }
        else {
            std::cerr << "未知参数: " << arg << std::endl;
            printUsage(std::cerr);
            return 1;
        }
    }

    if (inputPath.empty()) {
        printUsage(std::cerr);
        return 1;
    }

    std::string data;

    Contexts contexts;
    if (readFile(outputPath, &data))
    {
        TiXmlDocument doc;
        if (doc.Parse(data.c_str()))
        {
            ParseContent(doc.RootElement(), &contexts);
        }
    }

    data.clear();
    if (!readFile(inputPath, &data)) {
        std::cerr << "无法打开文件: " << inputPath << std::endl;
        return 1;
    }
    if (inputPath[0] == '"')
        inputPath = inputPath.substr(1, inputPath.length() - 2);
    TiXmlDocument doc;
    if (!doc.Parse(data.c_str())) {
        std::cerr << "XML 解析失败: " << inputPath
                  << " (line " << doc.ErrorRow() << "): " << doc.ErrorDesc() << std::endl;
        return 1;
    }
    if (!doc.RootElement()) {
        std::cerr << "XML 中没有根节点: " << inputPath << std::endl;
        return 1;
    }

    collectContexts(doc.RootElement(), contexts, tsAttribes, keyAttr, bText);

    if (!writeTsFile(outputPath, contexts, inputPath)) {
        std::cerr << "无法写入文件: " << outputPath << std::endl;
        return 1;
    }

    std::size_t messageCount = 0;
    for (auto itr : contexts)
        messageCount += itr.second.size();

    std::cout << "已生成 " << outputPath << " (context: " << contexts.size()
              << ", message: " << messageCount << ")" << std::endl;
    return 0;
}
