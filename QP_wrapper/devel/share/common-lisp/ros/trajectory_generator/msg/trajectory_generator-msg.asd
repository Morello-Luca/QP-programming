
(cl:in-package :asdf)

(defsystem "trajectory_generator-msg"
  :depends-on (:roslisp-msg-protocol :roslisp-utils :geometry_msgs-msg
               :std_msgs-msg
)
  :components ((:file "_package")
    (:file "CartesianState" :depends-on ("_package_CartesianState"))
    (:file "_package_CartesianState" :depends-on ("_package"))
  ))