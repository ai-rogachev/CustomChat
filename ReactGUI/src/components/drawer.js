import React from 'react'
import './styles/drawer.css'

export default class SlideDrawer extends React.Component {
    render() {
        let drawerClass = 'side-drawer';
        if (this.props.show) {
            drawerClass = 'side-drawer open';
        }

        return (
            <div className={drawerClass}>
                {this.props.children}
            </div>
        )
    }
}