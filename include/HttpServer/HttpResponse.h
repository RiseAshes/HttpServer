#ifndef HTTPRESPONSE_H
#define HTTPRESPONSE_H

#include <muduo/net/TcpServer.h>

using namespace std;
using namespace muduo;
using namespace muduo::net;

namespace http
{

// HttpResponse 类用于表示和构建 HTTP 响应报文
class HttpResponse 
{
public:
    // HTTP 状态码枚举类型
    enum HttpStatusCode
    {
        kUnknown,                   // 未知状态
        k200Ok = 200,               // 200 OK，成功
        k204NoContent = 204,        // 204 无内容
        k301MovedPermanently = 301, // 301 永久重定向
        k400BadRequest = 400,       // 400 错误请求
        k401Unauthorized = 401,     // 401 未授权
        k403Forbidden = 403,        // 403 禁止访问
        k404NotFound = 404,         // 404 未找到
        k409Conflict = 409,         // 409 冲突
        k500InternalServerError = 500 // 500 服务器内部错误
    };

    // 构造函数，默认连接关闭
    HttpResponse(bool close = true)
        : statusCode_(kUnknown)
        , closeConnection_(close)
    {}

    // 设置 HTTP 版本号（如 "HTTP/1.1"）
    void setVersion(string version)
    { httpVersion_ = version; }

    // 设置响应状态码
    void setStatusCode(HttpStatusCode code)
    { statusCode_ = code; }

    // 获取响应状态码
    HttpStatusCode getStatusCode() const
    { return statusCode_; }

    // 设置状态消息（如 "OK"、"Not Found"）
    void setStatusMessage(const string message)
    { statusMessage_ = message; }

    // 设置是否关闭连接
    void setCloseConnection(bool on)
    { closeConnection_ = on; }

    // 获取连接关闭标志
    bool closeConnection() const
    { return closeConnection_; }
    
    // 设置响应内容类型（如 "text/html"、"application/json"）
    void setContentType(const string& contentType)
    { addHeader("Content-Type", contentType); }

    // 设置响应内容长度
    void setContentLength(uint64_t length)
    { addHeader("Content-Length", to_string(length)); }

    // 添加响应头部字段
    void addHeader(const string& key, const string& value)
    { headers_[key] = value; }
    
    // 设置响应体内容
    void setBody(const string& body)
    { 
        body_ = body;
        // body_ += "\0";
    }

    // 设置响应状态行（如 "HTTP/1.1 200 OK"）
    void setStatusLine(const string& version,
                         HttpStatusCode statusCode,
                         const string& statusMessage);

    // 设置错误响应头（可扩展）
    void setErrorHeader(){}

    // 将响应内容追加到缓冲区，用于发送
    void appendToBuffer(Buffer* outputBuf) const;

private:
    string httpVersion_; // HTTP 版本号
    HttpStatusCode statusCode_; // 响应状态码
    string statusMessage_; // 状态消息
    bool closeConnection_; // 是否关闭连接
    map<string, string> headers_; // 响应头部字段
    string body_; // 响应体内容
    bool isFile_; // 是否为文件响应（可扩展）
};

} // namespace http

#endif