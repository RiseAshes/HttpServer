#include "HttpResponse.h"

namespace http
{
// 将响应内容追加到缓冲区，用于发送
void HttpResponse::appendToBuffer(Buffer* outputBuf) const
{
    // HttpResponse封装的信息格式化输出
    char buf[32]; 
    // 状态信息分开存储，避免格式化字符串时长度不够
    snprintf(buf, sizeof(buf), "%s %d ", httpVersion_.c_str(), statusCode_);
    
    outputBuf->append(buf); // 版本 状态码
    outputBuf->append(statusMessage_); // 状态信息
    outputBuf->append("\r\n");

    if (closeConnection_) // 思考一下这些地方是不是可以直接移入近headers_中
    {
        outputBuf->append("Connection: close\r\n");
    }
    else
    {
        //snprintf(buf, sizeof buf, "Content-Length: %zd\r\n", body_.size());
        //outputBuf->append(buf);
        outputBuf->append("Connection: Keep-Alive\r\n");
    }

    for (const auto& header : headers_)
    { // 为什么这里不用格式化字符串？因为key和value的长度不定
        outputBuf->append(header.first);
        outputBuf->append(": "); 
        outputBuf->append(header.second);
        outputBuf->append("\r\n");
    }
    outputBuf->append("\r\n");
    
    outputBuf->append(body_);
}

// 设置响应状态行（如 "HTTP/1.1 200 OK"）
void HttpResponse::setStatusLine(const std::string& version,
                                 HttpStatusCode statusCode,
                                 const std::string& statusMessage)
{
    httpVersion_ = version;
    statusCode_ = statusCode;
    statusMessage_ = statusMessage;
}

} // namespace http