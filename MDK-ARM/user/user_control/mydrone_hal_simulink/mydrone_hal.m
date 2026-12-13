% 1. 提取机体速度 (假设为 N x 2)
vel_body = [out.vel_body_vel_x, out.vel_body_vel_y];
N = size(vel_body, 1);

% 2. 预分配世界速度矩阵 (大小与数据量保持一致)
vel_world = zeros(N, 2);

% 3. 循环进行坐标转换
for i = 1 : N
    
    cur_vel_body = [out.vel_body_vel_x(i); out.vel_body_vel_y(i)];

    % world = R(yaw) * vel;
    % 

    R = [cosd(out.vel_yaw(i)), -sind(out.vel_yaw(i));
           sind(out.vel_yaw(i)),  cosd(out.vel_yaw(i))];
    cur_vel_world = R * cur_vel_body;

    vel_world(i, :) = [cur_vel_world(1), cur_vel_world(2)]; 
end