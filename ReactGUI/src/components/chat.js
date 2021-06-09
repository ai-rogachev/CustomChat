import React from "react";

export class ChatMessage {
  static lastId = 0;
  
  type
  sender;
  data;
  received;
  id;
  time;

  constructor(uid, text) {
    this.type = "message"
    this.sender = new ChatUser(uid);
    this.data = new ChatData(text);
    this.received = false;
    this.id = ++ChatMessage.lastId;
    this.time =  new Date().toLocaleTimeString();
  }
}

export class ChatData {
  text = "";

  constructor(text) {
    this.text = text;
  }
}

export class ChatUser {
  uid;

  constructor(uid, groupMessage) {
    this.uid = uid;
  }
}

export class ChatView extends React.Component {
  id;
  messageText;
  uid;
  groupMessage;

  constructor(props) {
    super(props);

     // получатель
    this.id = "";
    // текст сообщения
    this.messageText = null; 
    // все сообщения в чате
    this.uid = "me";
    // все сообщения в чате
    this.groupMessage = props.allMessages;
  }

  scrollToBottom = () => {
    this.messagesEnd.scrollIntoView({ behavior: "smooth" });
  }

  render() {   
    return (
      <div className="chatWindow">
        <ul className="chat" id="chatList">
          {" "}
          {this.groupMessage.map((data) => (
            <div key={data.id}>
              {data.received === false ? (
                <li className="self">
                  <div className="msg">
                    <time>{data.time}</time>
                    <p>{data.sender.uid}</p>
                    <div className="message">{data.data.text}</div>
                  </div>
                </li>
              ) : (
                <li className="other">
                  <div className="msg">
                    <time>{data.time}</time>
                    <p>{data.sender.uid}</p>
                    <div className="message">{data.data.text}</div>
                  </div>
                </li>
              )}
            </div>
          ))}
        </ul>
      </div>
    );
  }
}
