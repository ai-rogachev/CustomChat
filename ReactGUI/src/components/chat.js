import React from "react";

export class ChatMessage {
  sender;
  data;

  constructor(uid, text) {
    this.sender = new ChatUser(uid);
    this.data = new ChatData(text);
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
  constructor(props) {
    super(props);

    this.state = {
      id: "", // получатель
      messageText: null, // текст сообщения

      user: {
        // все сообщения в чате
        uid: "me",
        groupMessage: props.allMessages,
      }, // пользователи чата
    };
  }

  render() {
    return (
      <div className="chatWindow">
        <ul className="chat" id="chatList">
          {" "}
          {this.state.user.groupMessage.map((data) =>
            this.state.user.uid === data.sender.uid ? (
              <li className="self">
                <div className="msg">
                  <p>{data.sender.uid}</p>
                  <div className="message">{data.data.text}</div>
                </div>
              </li>
            ) : (
              <li className="other">
                <div className="msg">
                  <p>{data.sender.uid}</p>
                  <div className="message">{data.data.text}</div>
                </div>
              </li>
            )
          )}
        </ul>
      </div>
    );
  }
}