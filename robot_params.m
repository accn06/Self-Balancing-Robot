%% Self-balancing robot: parameters and linear model
g = 9.81;

% Mechanics
M = 1.3;           % kg (chassis + wheels)
m = 1.225;         % kg (body)
l = 0.12;          % m  (axle to body centre of mass)
I = 0.5*m*l^2;     % kg*m^2 (rough estimate)
r = 0.034;         % m  (wheel radius)
b_mech = 0.0;      % N*s/m (mechanical rolling drag)

% Motor and drive
N   = 30;          % gear ratio (motor:wheel)
eta = 0.8;         % gearbox efficiency
Kt  = 0.025;       % N*m/A
Ke  = 0.025;       % V*s/rad
R   = 3.0;         % Ohm
L   = 0.0003;      % H (neglected in the linear model)

% Derived
a  = eta*N*Kt/(R*r);            % force per volt
bE = eta*N^2*Kt*Ke/(R*r^2);     % damping from back-EMF
B  = b_mech + bE;               % total damping

% Theta(s)/V(s) = K s^2 / (D4 s^4 + D3 s^3 + D2 s^2 + D1 s)
% Gravity terms are negative because the pendulum is inverted
D4 = (M+m)*(I+m*l^2) - (m*l)^2;
D3 = B*(I+m*l^2);
D2 = -(M+m)*m*g*l;
D1 = -B*m*g*l;
K  = -a*m*l;

GthV = tf([K 0 0],[D4 D3 D2 D1 0]);
Ts   = 0.005;                   % s, matches the Arduino loop
Gd   = c2d(GthV,Ts,'tustin');
