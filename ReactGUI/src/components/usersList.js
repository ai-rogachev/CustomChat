import React from "react";

export class ChatUser {
    static lastId = 0;
    name;
    id;

    constructor(name) {
        this.name = name;
        this.id = ++ChatUser.lastId;
    }
}

export class UsersList extends React.Component {
    id;
    users;

    constructor(props) {
        super(props);

        this.id = "";
        this.users = props.users;
    }

    render() {
        return (
            <div className="usersWindow">
                <ul className="users" id="usersList">
                    {this.users.map((data) => (
                        <div key={data.id}>
                            <li className="user">
                                <div className="user-item">
                                    <div className="user-name">{data.name}</div>
                                </div>
                            </li>
                        </div>))}
                </ul>
            </div>
        ); // return
    } // render
} // class