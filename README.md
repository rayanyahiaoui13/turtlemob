# turtlemob

##Proejt robotique de RAYAN et Yves Harold 


code pour lancer notre launchfile de joystick et turtlesim
commande : `ros2 launch my_teleop_joy teleop_joy.launch.py scale_linear:=5.0 scale_angular:=3.5 


## Lancer la simulation, le SLAM et la téléopération

Pour relancer l'environnement complet (Gazebo, SLAM, RViz configuré et contrôle clavier), ouvrir **4 terminaux** dans le conteneur Docker et exécuter les commandes suivantes :

### 1. Lancer la simulation Gazebo (monde maison)
```bash
ros2 launch turtlebot3_gazebo turtlebot3_house.launch.py

```
###2. Lancer le SLAM (cartographie en temps réel)
```bash

ros2 launch slam_toolbox online_async_launch.py use_sim_time:=true
 
``` 
###3. Lancer RViz avec la configuration du projet
```bash

source ~/robmob_ws/install/local_setup.bash
ros2 launch robmob_bringup rviz.launch.py

```
###Lancer la téléopération au clavier

Garder le focus sur ce terminal pour piloter le robot (Flèches ou Z/Q/S/D pour bouger, Espace pour stopper, x pour quitter) :
```bash

source ~/robmob_ws/install/local_setup.bash
ros2 run turtlebot_teleop_joy teleop_joy_node

``


###4. Sauvegarder la carte générée

Avant de fermer Gazebo et le SLAM, exporter la carte dans un nouveau terminal :
Bash

mkdir -p "$HOME/maps"
ros2 run nav2_map_server map_saver_cli -f "$HOME/maps/my_map"
