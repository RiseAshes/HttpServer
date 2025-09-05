#ifndef HTTPREQUEST_H
#define HTTPREQUEST_H

#include <map>
#include <string>
#include <unordered_map>

#include <muduo/base/Timestamp.h>

using namespace std;

namespace http
{

// HttpRequest 类用于表示和解析 HTTP 请求
class HttpRequest
{
public:
    // HTTP 方法枚举类型
    enum Method
    {
        kInvalid,   // 无效方法
        kGet,       // GET 方法
        kPost,      // POST 方法
        kHead,      // HEAD 方法
        kPut,       // PUT 方法
        kDelete,    // DELETE 方法
        kOptions    // OPTIONS 方法
    };
    
    // 构造函数，初始化方法和版本
    HttpRequest()
        : method_(kInvalid)
        , version_("Unknown")
    {
    }
    
    // 设置请求接收时间
    void setReceiveTime(muduo::Timestamp t);
    // 获取请求接收时间
    muduo::Timestamp receiveTime() const { return receiveTime_; }
    
    // 设置 HTTP 方法（如 GET/POST），返回是否合法
    bool setMethod(const char* start, const char* end);
    // 获取 HTTP 方法
    Method method() const { return method_; }

    // 设置请求路径
    void setPath(const char* start, const char* end);
    // 获取请求路径
    string path() const { return path_; }

    // 设置路径参数（RESTful 风格参数）
    void setPathParameters(const string &key, const string &value);
    // 获取路径参数
    string getPathParameters(const string &key) const;

    // 设置查询参数（URL 问号后的参数）
    void setQueryParameters(const char* start, const char* end);
    // 获取查询参数
    string getQueryParameters(const string &key) const;
    
    // 设置 HTTP 版本
    void setVersion(string v)
    {
        version_ = v;
    }

    // 获取 HTTP 版本
    string getVersion() const
    {
        return version_;
    }
    
    // 添加请求头部字段
    void addHeader(const char* start, const char* colon, const char* end);
    // 获取指定请求头部字段
    string getHeader(const string& field) const;

    // 获取所有请求头部字段
    const map<string, string>& headers() const
    { return headers_; }

    // 设置请求体内容（字符串方式）
    void setBody(const string& body) { content_ = body; }
    // 设置请求体内容（指针方式）
    void setBody(const char* start, const char* end) 
    { 
        if (end >= start) 
        {
            content_.assign(start, end - start); 
        }
    }
    
    // 获取请求体内容
    string getBody() const
    { return content_; }

    // 设置请求体长度
    void setContentLength(uint64_t length)
    { contentLength_ = length; }
    
    // 获取请求体长度
    uint64_t contentLength() const
    { return contentLength_; }

    // 与另一个 HttpRequest 对象交换内容
    void swap(HttpRequest& that);

private:
    Method method_; // 请求方法
    string version_; // HTTP 版本
    string path_; // 请求路径
    unordered_map<string, string> pathParameters_; // 路径参数
    unordered_map<string, string> queryParameters_; // 查询参数
    muduo::Timestamp receiveTime_; // 接收时间
    map<string, string> headers_; // 请求头部字段
    string content_;          // 请求体内容
    uint64_t contentLength_ { 0 }; // 请求体长度
};  

} // namespace http

#endif