#include "MessageHandler.h"

MessageHandler msgHandler;

MessageHandler::MessageHandler() {

}

MessageHandler::~MessageHandler() {

}

void MessageHandler::sendMessage(std::string_view fileName, uint32_t rowNumber, uint32_t columnNumber, MessageHandler::MessageType messageType, std::string_view messageText){
    std::string outMessage;
    outMessage.clear();
    outMessage.append("[");
    outMessage.append(fileName); // Eventualy use formater function
    outMessage.append("]:(" + std::to_string(rowNumber) + ")(" + std::to_string(columnNumber) + "):");
    switch (messageType) {
    case MessageType::isError:
        outMessage.append("error:");
        break;
    case MessageType::isWarning:
        outMessage.append("warning:");
        break;
    case MessageType::isInfo:
        outMessage.append("info:");
        break;
    case MessageType::isMessage:
        outMessage.append("message:");
        break;
    case MessageType::isData:
        outMessage.append("data:");
        break;
    default:
        break;
    }
    outMessage.append(messageText);
    outMessage.append("\n");
    if(messageType == MessageType::isData){
        std::cout << outMessage;
    }else{
        std::cerr << outMessage;
    }
    if (messageType == MessageType::isError){
        throw TapeLoaderFault{}; // If message is an error the TapeLoader will be quit
    }
}