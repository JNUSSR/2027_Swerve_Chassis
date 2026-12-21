function results = verify_headless_model()
% Run against the live model, plus exact-source state-machine boundary tests.
model = 'SwerveControl';
modelDir = 'E:/JNU_SSR/2027_Swerve_Simulink/model';
root = fileparts(mfilename('fullpath'));
addpath(root);
if isfolder(modelDir)
    addpath(modelDir,'-begin');
end
if ~bdIsLoaded(model)
    load_system(fullfile(modelDir,[model '.slx']));
end
chart = find(sfroot,'-isa','Stateflow.EMChart', ...
    'Path',Simulink.ID.getFullName([model ':321']));
expected = strrep(fileread(fullfile(root,'command_frame_source.m')), ...
    'command_frame_source(', 'fcn(');
assert(strcmp(chart.Script,expected),'Test source differs from embedded source.');
test_state_machine();

t = (0:0.001:10)';
n = numel(t);
u.enable = true(n,1);
u.yaw = zeros(n,1,'single');
u.gyro_z = zeros(n,1,'single');
u.twist = zeros(n,3,'single');
u.dm_pos = repmat(single([0.026 0.0364 0.029 -0.075]),n,1);
u.dji_vel = zeros(n,4,'single');
u.field_requested = false(n,1);
u.twist(t>=1 & t<2,:) = repmat(single([1 0 0]),sum(t>=1 & t<2),1);
u.field_requested(t>=1.2 & t<1.4 | t>=1.6 & t<6) = true;
u.gyro_z(t>=2 & t<2.2) = single(0.1);
u.dji_vel(t>=2.2 & t<2.4,:) = single(30);
u.yaw(t>=3 & t<4) = single(pi/2);
u.yaw(t>=4 & t<5) = single(pi);
u.yaw(t>=5 & t<8) = single(-pi+0.01);
u.twist(t>=3 & t<6.5,:) = repmat(single([2 0.7 3]),sum(t>=3 & t<6.5),1);
u.enable(t>=8 & t<8.1) = false;
u.field_requested(t>=8.1) = true;
u.yaw(t>=8) = single(0.8);
u.twist(t>=8.1 & t<8.5,1) = single(0.5);
u.twist(t>=9,1) = single(0.5);
in = make_input(model,u,t);
out = sim(in);
activeTrace = sample(out,'field_active',true(size(t)));
fprintf('Integrated mode changes at %s s\n',mat2str(t(find(diff(activeTrace)~=0)+1)'));
assert(all(~sample(out,'field_active',t<2.49)));
assert(all(sample(out,'field_pending',t>=1.2 & t<1.4)));
assert(all(~sample(out,'field_pending',t>=1.4 & t<1.6)));
assert(all(sample(out,'field_active',t>=2.60 & t<6.5)));
assert(all(~sample(out,'field_active',t>=7.9 & t<8)));
assert(all(abs(sample(out,'twist_body',t>=8.1 & t<8.5))<1e-7,'all'));
assert(all(sample(out,'field_active',t>=8.7)));
assert(max(abs(sample(out,'field_yaw_ref',t>=8.7)-single(0.8)))<1e-6);
body = sample(out,'twist_body',t>=3 & t<4);
assert(max(abs(body(:,1)-single(0.7)))<1e-5);
assert(max(abs(body(:,2)+single(2)))<1e-5);
assert(all(body(:,3)==single(3)));
drive = out.logsout.get('drive_ref').Values.Data;
assert(all(isfinite(drive),'all') && max(abs(drive),[],'all')<=single(800));
reset = logical(sample(out,'heading_reset',true(size(t))));
target = sample(out,'target_yaw',true(size(t)));
assert(max(abs(target(reset)-u.yaw(reset)))<1e-6);
sweepPeak = test_rotation_sweep(model);

% Body-frame commands with zero lead must preserve the saved baseline.
u.field_requested(:) = false;
in = make_input(model,u,t);
out = sim(in);
newOutput = out.yout.get(1).Values;
baselineDir = fullfile(root,'..','..','build','model-tests');
if ~isfolder(baselineDir), mkdir(baselineDir); end
baselineFile = fullfile(baselineDir,'HeadlessBaseline.slx');
copyfile('E:/JNU_SSR/2027_Swerve_Simulink/baselines/SwerveControl_v1_34_before.slx.bak',baselineFile);
addpath(baselineDir);
u = rmfield(u,'field_requested');
in = make_input('HeadlessBaseline',u,t);
out = sim(in);
oldOutput = out.yout.get(1).Values;
names = fieldnames(oldOutput);
for k = 1:numel(names)
    assert(isequaln(newOutput.(names{k}).Data,oldOutput.(names{k}).Data), ...
        'Body-mode baseline mismatch in %s',names{k});
end
close_system('HeadlessBaseline',0);
results = struct('state_machine','passed','integrated_simulation','passed', ...
    'zero_lead_body_baseline','bit_exact','max_drive_ref',max(abs(drive),[],'all'), ...
    'rotation_sweep_max_drive_ref',sweepPeak,'samples',n);
disp(results);
save(fullfile(baselineDir,'headless_validation.mat'),'results');
end

function in = make_input(model,u,t)
names = fieldnames(u);
bus = struct;
for k = 1:numel(names)
    bus.(names{k}) = timeseries(u.(names{k}),t);
    bus.(names{k}).DataInfo.Interpolation = tsdata.interpolation('zoh');
end
ds = Simulink.SimulationData.Dataset;
ds = ds.addElement(bus,'Chassis_Input_Bus');
in = Simulink.SimulationInput(model);
in = in.setExternalInput(ds);
in = in.setModelParameter('StopTime',num2str(t(end)), ...
    'ReturnWorkspaceOutputs','on','SaveFormat','Dataset','SimulationMode','normal');
end

function data = sample(out,name,selection)
signal = out.logsout.get(name).Values;
data = signal.Data;
data = squeeze(data);
if size(data,1) ~= numel(signal.Time), data = data'; end
data = interp1(signal.Time,double(data),(0:numel(selection)-1)'*0.001,'previous','extrap');
data = data(selection,:);
end

function test_state_machine()
zero = zeros(3,1,'single');
wheels = zeros(4,1,'single');
clear command_frame_source;
for k = 1:200
    [body,~,active] = step(zero,0,0,false,zero,wheels,true,0);
    assert(~active && all(body==0));
end
for k = 1:99
    [~,reset,active] = step(zero,0,0,true,zero,wheels,true,0);
    assert(~active && ~reset);
end
[~,reset,active] = step(zero,0,0,true,zero,wheels,true,0);
assert(active && reset);
for angle = [0 pi/2 -pi/2 pi -pi 3*pi 8*pi+0.4]
    twist = single([0.6;0.2;0.7]);
    [body,~,active] = step(twist,angle,0.7,true,zero,wheels,true,0);
    reference = single([cos(single(angle))*twist(1)+sin(single(angle))*twist(2); ...
        -sin(single(angle))*twist(1)+cos(single(angle))*twist(2);twist(3)]);
    assert(active && max(abs(body-reference))<1e-6);
    [lead,~,~] = step(twist,angle,0.7,true,zero,wheels,true,0.04);
    predicted = single(angle)+single(0.7)*single(0.04);
    assert(abs(lead(1)-(cos(predicted)*twist(1)+sin(predicted)*twist(2)))<1e-6);
end
% A pending body request preserves active field commands and cancels instantly.
[body,~,active,pending] = step(single([1;0;0]),pi/2,0,true,zero,wheels,false,0);
assert(active && pending && abs(body(2)+1)<1e-6);
[~,~,active,pending] = step(zero,pi/2,0,true,zero,wheels,true,0);
assert(active && ~pending);
% Each independent stop condition blocks switching.
for condition = 1:5
    for k = 1:120
        planned = zero;
        feedback = wheels;
        gyro = 0;
        twist = zero;
        yaw = pi/2;
        switch condition
            case 1, planned(1) = single(0.021);
            case 2, planned(3) = single(0.021);
            case 3, feedback(1) = single(20);
            case 4, gyro = 0.081;
            case 5, yaw = pi/2 + 0.03*mod(k,2);
        end
        [~,~,active] = step(twist,yaw,gyro,true,planned,feedback,false,0);
        assert(active);
    end
end
for k = 1:100
    [~,reset,active] = step(zero,pi/2,0,true,zero,wheels,false,0);
end
assert(~active && reset);
% Crossing the wrap boundary within 0.02 rad still qualifies.
clear command_frame_source;
for k = 1:100
    yaw = pi-0.005+0.01*mod(k,2);
    yaw = atan2(sin(yaw),cos(yaw));
    [~,~,active,~,ref] = step(zero,yaw,0,true,zero,wheels,true,0);
end
assert(active);
assert(abs(ref-single(pi-0.005))<1e-6);
% Non-neutral startup remains zero until centered and settled.
clear command_frame_source;
for k = 1:150
    [body,~,active] = step(single([1;0;0]),0.4,0,true,zero,wheels,true,0);
    assert(~active && all(body==0));
end
for k = 1:100
    [~,~,active] = step(zero,0.4,0,true,zero,wheels,true,0);
end
assert(active);
end

function peak = test_rotation_sweep(model)
t = (0:0.001:6)';
n = numel(t);
u.enable = true(n,1);
angle = single(max(0,t-0.4)*3);
u.yaw = atan2(sin(angle),cos(angle));
u.gyro_z = single(3*(t>=0.4));
u.twist = repmat(single([2 1 3]),n,1);
u.twist(t<0.4,:) = 0;
u.dm_pos = repmat(single([0.026 0.0364 0.029 -0.075]),n,1);
u.dji_vel = zeros(n,4,'single');
u.field_requested = true(n,1);
peak = single(0);
for lead = [0 0.025]
    in = make_input(model,u,t);
    in = in.setBlockParameter(Simulink.ID.getFullName([model ':308']), ...
        'TranslationLeadTime',sprintf('single(%.6f)',lead));
    out = sim(in);
    body = sample(out,'twist_body',true(size(t)));
    projected = u.yaw+u.gyro_z*single(lead);
    expected = [cos(projected).*u.twist(:,1)+sin(projected).*u.twist(:,2), ...
        -sin(projected).*u.twist(:,1)+cos(projected).*u.twist(:,2),u.twist(:,3)];
    assert(max(abs(body(t>=0.4,:)-double(expected(t>=0.4,:))),[],'all')<1e-5);
    drive = out.logsout.get('drive_ref').Values.Data;
    assert(all(isfinite(drive),'all') && max(abs(drive),[],'all')<=single(800));
    peak = max(peak,max(abs(drive),[],'all'));
    planned = sample(out,'twist_planned',true(size(t)));
    world = [cos(u.yaw).*planned(:,1)-sin(u.yaw).*planned(:,2), ...
        sin(u.yaw).*planned(:,1)+cos(u.yaw).*planned(:,2)];
    deltaWorld = diff(world);
    deltaWz = diff(planned(:,3));
    deltaX = cos(u.yaw(2:end)).*deltaWorld(:,1)+sin(u.yaw(2:end)).*deltaWorld(:,2);
    deltaY = -sin(u.yaw(2:end)).*deltaWorld(:,1)+cos(u.yaw(2:end)).*deltaWorld(:,2);
    for x = [-0.34 0.34]
        for y = [-0.34 0.34]
            assert(max(hypot(deltaX-y*deltaWz,deltaY+x*deltaWz))<=0.00211);
        end
    end
end
% A steady mixed command with aligned feedback exercises the speed ceiling.
t = (0:0.001:4)';
n = numel(t);
u.enable = true(n,1);
u.yaw = zeros(n,1,'single');
u.gyro_z = zeros(n,1,'single');
u.twist = repmat(single([2 1 3]),n,1);
u.twist(t<0.4,:) = 0;
offset = single([0.026 0.0364 0.029 -0.075]);
u.dm_pos = repmat(offset,n,1);
x = single([0.34 0.34 -0.34 -0.34]);
y = single([0.34 -0.34 -0.34 0.34]);
aligned = offset-atan2(single(1)+single(3)*x,single(2)-single(3)*y);
u.dm_pos(t>=0.4,:) = repmat(aligned,sum(t>=0.4),1);
u.dji_vel = zeros(n,4,'single');
u.field_requested = true(n,1);
in = make_input(model,u,t);
out = sim(in);
drive = out.logsout.get('drive_ref').Values.Data;
assert(all(isfinite(drive),'all') && max(abs(drive),[],'all')<=single(800));
assert(max(abs(drive),[],'all')>=single(790));
peak = max(peak,max(abs(drive),[],'all'));
end

function [body,reset,active,pending,ref] = step(twist,yaw,gyro,ready,planned,wheels,request,lead)
[body,reset,active,pending,ref] = command_frame_source(twist,single(yaw),single(gyro), ...
    ready,planned,wheels,request,single(lead),single(0.05),single(3591/187));
end
