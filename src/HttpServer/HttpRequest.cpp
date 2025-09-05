#include "HttpRequest.h"

namespace http
{

// 设置请求接收时间
void HttpRequest::setReceiveTime(muduo::Timestamp t)
{
    receiveTime_ = t;
}

// 设置 HTTP 方法（如 GET/POST），并判断是否合法
bool HttpRequest::setMethod(const char *start, const char *end)
{
    assert(method_ == kInvalid);
    string m(start, end); // [start, end)
    if (m == "GET")
    {
        method_ = kGet;
    }
    else if (m == "POST")
    {
        method_ = kPost;
    }
    else if (m == "PUT")
    {
        method_ = kPut;
    }
    else if (m == "DELETE")
    {
        method_ = kDelete;
    }
    else if (m == "OPTIONS")
    {
        method_ = kOptions;
    }
    else
    {
        method_ = kInvalid;
    }

    return method_ != kInvalid;
}

// 设置请求路径
void HttpRequest::setPath(const char *start, const char *end)
{
    path_.assign(start, end);
}

// 设置路径参数（RESTful 风格参数）
void HttpRequest::setPathParameters(const string &key, const string &value)
{
    pathParameters_[key] = value;
}

// 获取指定路径参数
string HttpRequest::getPathParameters(const string &key) const
{
    auto it = pathParameters_.find(key);
    if (it != pathParameters_.end())
    {
        return it->second;
    }
    return "";
}

// 获取指定查询参数
string HttpRequest::getQueryParameters(const string &key) const
{
    auto it = queryParameters_.find(key);
    if (it != queryParameters_.end())
    {
        return it->second;
    }
    return "";
}

// 解析 URL 问号后的查询参数，并存储到 queryParameters_
// 例如：?a=1&b=2
void HttpRequest::setQueryParameters(const char *start, const char *end)
{
    string argumentStr(start, end);
    string::size_type pos = 0;
    string::size_type prev = 0;

    // 按 & 分割多个参数
    while ((pos = argumentStr.find('&', prev)) != string::npos)
    {
        string pair = argumentStr.substr(prev, pos - prev);
        string::size_type equalPos = pair.find('=');

        if (equalPos != string::npos)
        {
            string key = pair.substr(0, equalPos);
            string value = pair.substr(equalPos + 1);
            queryParameters_[key] = value;
        }

        prev = pos + 1;
    }

    // 处理最后一个参数
    string lastPair = argumentStr.substr(prev);
    string::size_type equalPos = lastPair.find('=');
    if (equalPos != string::npos)
    {
        string key = lastPair.substr(0, equalPos);
        string value = lastPair.substr(equalPos + 1);
        queryParameters_[key] = value;
    }
}

// 添加请求头部字段
void HttpRequest::addHeader(const char *start, const char *colon, const char *end)
{
    string key(start, colon);
    ++colon;
    while (colon < end && isspace(*colon))
    {
        ++colon;
    }
    string value(colon, end);
    while (!value.empty() && isspace(value[value.size() - 1])) // 消除尾部空格
    {
        value.resize(value.size() - 1);
    }
    headers_[key] = value;
}

// 获取指定请求头部字段
string HttpRequest::getHeader(const string &field) const
{
    string result;
    auto it = headers_.find(field);
    if (it != headers_.end())
    {
        result = it->second;
    }
    return result;
}

// 与另一个 HttpRequest 对象交换内容
void HttpRequest::swap(HttpRequest &that)
{
    std::swap(method_, that.method_);
    std::swap(path_, that.path_);
    std::swap(pathParameters_, that.pathParameters_);
    std::swap(queryParameters_, that.queryParameters_);
    std::swap(version_, that.version_);
    std::swap(headers_, that.headers_);
    std::swap(receiveTime_, that.receiveTime_);
}

} // namespace http