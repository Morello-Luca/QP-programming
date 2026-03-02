#!/usr/bin/env python3
import rospy
import numpy as np
import math
from scipy.spatial.transform import Rotation as R

# Messaggi ROS
from geometry_msgs.msg import Pose, PoseStamped, Twist, Accel, Quaternion
from std_msgs.msg import Float64
from franka_msgs.msg import FrankaState
# Importa il messaggio custom generato
from trajectory_generator.msg import CartesianState

class TrajCore:
    """Classe matematica pura"""
    @staticmethod
    def poly5(t, T):
        if T <= 0: return 1.0, 0.0, 0.0
        tau = t / T
        tau = np.clip(tau, 0.0, 1.0)
        
        sigma = 10 * tau**3 - 15 * tau**4 + 6 * tau**5
        d_sigma = (30 * tau**2 - 60 * tau**3 + 30 * tau**4) / T
        dd_sigma = (60 * tau - 180 * tau**2 + 120 * tau**3) / (T**2)
        return sigma, d_sigma, dd_sigma

    @staticmethod
    def matrix_to_pose(matrix_4x4):
        """Converte matrice 4x4 (numpy) in Posizione e Quaternione ROS"""
        pos = matrix_4x4[:3, 3]
        
        # Estrae rotazione e converte in quaternione [x, y, z, w]
        # scipy usa convenzione standard
        rot = R.from_matrix(matrix_4x4[:3, :3])
        quat = rot.as_quat() # ritorna [x, y, z, w]
        
        return pos, quat

    @staticmethod
    def compute_delta_axis(Q0, Qf):
        """Calcola asse e angolo tra due quaternioni"""
        # Normalizza
        Q0 = Q0 / np.linalg.norm(Q0)
        Qf = Qf / np.linalg.norm(Qf)
        
        # Shortest path
        dot_p = np.dot(Q0, Qf)
        if dot_p < 0:
            Qf = -Qf
            dot_p = -dot_p
            
        omega = math.acos(np.clip(dot_p, -1.0, 1.0))
        
        # Calcolo asse (deltaQ = Qf * Q0^-1)
        # Implementazione compatta
        w0, x0, y0, z0 = Q0
        wf, xf, yf, zf = Qf
        
        # Quaternione differenza (prodotto Qf * coniugato(Q0))
        # dw non serve per l'asse
        dx = wf*x0 - xf*w0 - yf*z0 + zf*y0
        dy = wf*y0 + xf*z0 - yf*w0 - zf*x0
        dz = wf*z0 - xf*y0 + yf*x0 - zf*w0
        
        axis = np.array([dx, dy, dz])
        norm_ax = np.linalg.norm(axis)
        
        if norm_ax > 1e-6:
            axis = axis / norm_ax
        else:
            axis = np.array([0, 0, 1])
            
        return omega, axis, Q0, Qf, dot_p

class TrajectoryGeneratorNode:
    def __init__(self):
        rospy.init_node('trajectory_generator_node')

        self.rate_freq = rospy.get_param("~rate", 1000)
        self.rate = rospy.Rate(self.rate_freq)
        
        # Stato
        self.current_matrix = None # Matrice 4x4 attuale
        self.active_traj = None

        # --- SUBSCRIBERS ---
        # Input 1: Leggiamo direttamente lo stato grezzo del robot (Matrice O_T_EE)
        rospy.Subscriber("/franka_state_controller/franka_states", FrankaState, self.cb_franka_state, queue_size=1)
        
        # Input 2: Target (PoseStamped con tempo nello stamp)
        rospy.Subscriber("target_pose", PoseStamped, self.cb_target_pose, queue_size=1)

        # --- PUBLISHER ---
        # Output: Messaggio Custom con Pose, Vel, Accel
        self.pub = rospy.Publisher("desired_state", CartesianState, queue_size=10)

        rospy.loginfo("Trajectory Generator ready @ %dHz", self.rate_freq)
        rospy.loginfo("Listening to /franka_state_controller/franka_states")

    def cb_franka_state(self, msg):
        """Estrae O_T_EE dal messaggio FrankaState e lo converte in matrice 4x4."""
        # O_T_EE è un array di 16 float (Column-Major)
        # Lo reshape in 4x4 usando order='F' (Fortran/Column-major)
        try:
            self.current_matrix = np.array(msg.O_T_EE).reshape((4, 4), order='F')
        except Exception as e:
            rospy.logerr(f"Errore conversione matrice: {e}")

    def cb_target_pose(self, msg):
        """Avvia la traiettoria."""
        if self.current_matrix is None:
            rospy.logwarn("Target ricevuto ma nessuna posa Franka nota. Ignoro.")
            return

        # Estrai Tempo T
        t_goal = msg.header.stamp.to_sec()
        T = t_goal if t_goal > 0 else 5.0
        
        rospy.loginfo(f"Nuovo Target! Tempo: {T}s")

        # Calcoli P0 e Pf
        # P0 dalla matrice corrente
        P0 = self.current_matrix[:3, 3]
        # Q0 dalla matrice corrente
        rot0 = R.from_matrix(self.current_matrix[:3, :3])
        Q0 = rot0.as_quat() # [x,y,z,w]

        # Pf dal messaggio
        Pf = np.array([msg.pose.position.x, msg.pose.position.y, msg.pose.position.z])
        # Qf dal messaggio (ROS usa [x,y,z,w])
        Qf = np.array([msg.pose.orientation.x, msg.pose.orientation.y, 
                       msg.pose.orientation.z, msg.pose.orientation.w])

        # Calcoli asse/angolo
        omega, axis, Q0_n, Qf_n, dot_p = TrajCore.compute_delta_axis(Q0, Qf)

        self.active_traj = {
            't_start': rospy.Time.now().to_sec(),
            'T': T,
            'P0': P0, 'Pf': Pf,
            'Q0': Q0_n, 'Qf': Qf_n, 
            'omega': omega, 'axis': axis
        }

    def run(self):
        while not rospy.is_shutdown():
            if self.active_traj:
                self.process_traj()
            self.rate.sleep()

    def process_traj(self):
        t_now = rospy.Time.now().to_sec()
        t_elapsed = t_now - self.active_traj['t_start']
        T = self.active_traj['T']

        if t_elapsed >= T:
            # Fine traiettoria: invia stato finale fermo
            self.publish_state(self.active_traj['Pf'], self.active_traj['Qf'], 
                               np.zeros(3), np.zeros(3), 
                               np.zeros(3), np.zeros(3))
            self.active_traj = None
            rospy.loginfo("Traiettoria completata.")
            return

        # Calcolo sigma e derivate
        s, ds, dds = TrajCore.poly5(t_elapsed, T)
        
        # --- Posizione ---
        P = self.active_traj['P0'] + (self.active_traj['Pf'] - self.active_traj['P0']) * s
        V = (self.active_traj['Pf'] - self.active_traj['P0']) * ds
        A = (self.active_traj['Pf'] - self.active_traj['P0']) * dds
        
        # --- Rotazione (SLERP) ---
        omega_tot = self.active_traj['omega']
        Q0, Qf = self.active_traj['Q0'], self.active_traj['Qf']
        
        if omega_tot > 0.001:
            sin_o = math.sin(omega_tot)
            s0 = math.sin((1.0 - s) * omega_tot) / sin_o
            s1 = math.sin(s * omega_tot) / sin_o
            Q = s0 * Q0 + s1 * Qf
        else:
            Q = (1.0 - s) * Q0 + s * Qf
            Q = Q / np.linalg.norm(Q)

        # --- Velocità/Accelerazione Angolare ---
        # omega_vec = n * (Omega * ds)
        # alpha_vec = n * (Omega * dds)
        omega_vec = self.active_traj['axis'] * (omega_tot * ds)
        alpha_vec = self.active_traj['axis'] * (omega_tot * dds)
        
        self.publish_state(P, Q, V, omega_vec, A, alpha_vec)

    def publish_state(self, pos, quat_xyzw, lin, ang, acc_lin, acc_ang):
        msg = CartesianState()
        msg.header.stamp = rospy.Time.now()
        msg.header.frame_id = "world"
        
        # Pose
        msg.pose.position.x, msg.pose.position.y, msg.pose.position.z = pos
        msg.pose.orientation.x, msg.pose.orientation.y, msg.pose.orientation.z, msg.pose.orientation.w = quat_xyzw
        
        # Velocity
        msg.velocity.linear.x, msg.velocity.linear.y, msg.velocity.linear.z = lin
        msg.velocity.angular.x, msg.velocity.angular.y, msg.velocity.angular.z = ang
        
        # Acceleration
        msg.acceleration.linear.x, msg.acceleration.linear.y, msg.acceleration.linear.z = acc_lin
        msg.acceleration.angular.x, msg.acceleration.angular.y, msg.acceleration.angular.z = acc_ang
        
        self.pub.publish(msg)

if __name__ == '__main__':
    try:
        node = TrajectoryGeneratorNode()
        node.run()
    except rospy.ROSInterruptException:
        pass