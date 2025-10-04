#include "ParticleSystem.h"
#include <AEEngine.h>
#include <iostream>

ParticleSystem::ParticleSystem(unsigned int maxParticles, AEVec2 position, float speed, float particleDuration, u32 color, AEVec2 particleSize)
    : maxParticles(maxParticles), emitterPosition(position), speed(speed), particleDuration(particleDuration), color(color), particleSize(particleSize),
    emitRate(10.0f), // Emit 10 particles per second, adjust as needed
    timeAccumulator(0.0f),
    enableEmission(false)
{
    particles.reserve(maxParticles);
    emitDirection = { 0.0f, 0.0f };
}

ParticleSystem::~ParticleSystem()
{
    // Clean up mesh data
    for (auto& particle : particles)
    {
        if (particle.mesh) {
            AEGfxMeshFree(particle.mesh);
        }
    }
    particles.clear();
}

void ParticleSystem::Init(unsigned int _maxParticles, AEVec2 _position, float _speed,
    float _particleDuration, u32 _color, AEVec2 _particleSize,
    float _emitRate, bool _enableEmission, AEVec2 _emitDirection) 
{
    ForceStop();

    maxParticles = _maxParticles;
    emitterPosition = _position;
    speed = _speed;
    particleDuration = _particleDuration;
    color = _color;
    particleSize = _particleSize;
    emitRate = _emitRate;
    enableEmission = _enableEmission;
    emitDirection = _emitDirection;

    timeAccumulator = 0.0f;

    particles.reserve(maxParticles);

    if (enableEmission) 
    {
        for (unsigned int i = 0; i < maxParticles; ++i) 
        {
            Particle particle;
            InitializeParticle(particle);
            particles.push_back(particle);
        }
    }
}

void ParticleSystem::ForceStop()
{
    for (auto& particle : particles)
    {
        particle.elapsed = particle.duration + 10.0f;
    }
}


// Update the particle system
void ParticleSystem::Update(float dt) 
{
    for (auto& particle : particles) 
    {
        if (particle.elapsed < particle.duration) 
        {
            particle.position.x += particle.velocity.x * dt;
            particle.position.y += particle.velocity.y * dt;
            particle.elapsed += dt;
        }
    }

    timeAccumulator += dt;

    float particlesToEmit = emitRate * timeAccumulator;

    if (particlesToEmit >= 1.0f) 
    {
        int emitCount = static_cast<int>(particlesToEmit);
        Emit(emitCount); // Emit the calculated number of particles
        timeAccumulator -= emitCount / emitRate;
    }

    // Remove dead particles
    auto it = particles.begin();
    while (it != particles.end()) 
    {
        if (it->elapsed >= it->duration) 
        {
            if (it->mesh) 
            {
                AEGfxMeshFree(it->mesh); // Free the mesh before erasing
            }
            it = particles.erase(it); // Erase and move to next
        }
        else 
        {
            ++it;
        }
    }
}

// Render the particles
void ParticleSystem::Render()
{
    // Get the camera instance and its position and rotation
    Camera& camera = Camera::GetInstance();
    float camX, camY, camRotation;
    camera.GetPosition(camX, camY);
    camRotation = camera.GetRotation(); // Get the camera's rotation

    for (auto& particle : particles)
    {
        if (particle.elapsed < particle.duration)
        {
            AEGfxSetRenderMode(AE_GFX_RM_COLOR);

            // Transformation matrices
            AEMtx33 trans, scale, rotCam, finalTransform;
            // Apply scaling based on particle size
            AEMtx33Scale(&scale, particleSize.x * camera.GetZoom(), particleSize.y * camera.GetZoom());
            // Apply camera rotation
            AEMtx33Rot(&rotCam, -camRotation); // Negate to rotate in the correct direction

            // Create a translation matrix adjusted for camera position
            AEMtx33Trans(&trans, (particle.position.x - camX) * camera.GetZoom(), (particle.position.y - camY) * camera.GetZoom());

            // Combine transformations: first apply camera rotation, then translation, and finally scaling
            AEMtx33Concat(&finalTransform, &rotCam, &trans); // First apply camera rotation, then translate
            AEMtx33Concat(&finalTransform, &finalTransform, &scale); // Finally, apply scaling

            // Set the transformation matrix for rendering
            AEGfxSetTransform(finalTransform.m);
            AEGfxMeshDraw(particle.mesh, AE_GFX_MDM_TRIANGLES);
        }
    }
}


// Emit particles
void ParticleSystem::Emit(unsigned int count)
{
    if (!enableEmission) return;

    for (unsigned int i = 0; i < count && particles.size() < maxParticles; ++i)
    {
        Particle particle;
        InitializeParticle(particle);
        particles.push_back(particle);
    }
}


void ParticleSystem::EnableEmission(bool enable)
{
    enableEmission = enable;
}

void ParticleSystem::SetEmitRate(float newEmitRate)
{
    // Check for a non-negative emission rate
    if (newEmitRate >= 0.0f)
    {
        emitRate = newEmitRate;
    }
    else
    {
        emitRate = 0.0f;
    }
}

void ParticleSystem::SetEmitterPosition(const AEVec2& newPosition)
{
    emitterPosition = newPosition;
}

void ParticleSystem::SetParticleColor(u32 newColor) 
{
    color = newColor;
}

void ParticleSystem::SetParticleSize(const AEVec2& size) 
{
    particleSize = size;
}

void ParticleSystem::SetEmitDirection(const AEVec2& direction) 
{
    emitDirection = direction;
}


void ParticleSystem::InitializeParticle(Particle& particle)
{
    particle.position = emitterPosition;
    particle.velocity = AEVec2{ (float(rand()) / RAND_MAX - 0.5f) * 2 * speed, (float(rand()) / RAND_MAX - 0.5f) * 2 * speed };
    particle.duration = particleDuration;
    particle.elapsed = 0.0f;
    particle.size = particleSize;

    AEGfxMeshStart();
    AEGfxTriAdd(
        -particle.size.x / 2, -particle.size.y / 2, color, 0.0f, 0.0f,
        particle.size.x / 2, -particle.size.y / 2, color, 0.0f, 0.0f,
        -particle.size.x / 2, particle.size.y / 2, color, 0.0f, 0.0f);

    AEGfxTriAdd(
        particle.size.x / 2, -particle.size.y / 2, color, 0.0f, 0.0f,
        particle.size.x / 2, particle.size.y / 2, color, 0.0f, 0.0f,
        -particle.size.x / 2, particle.size.y / 2, color, 0.0f, 0.0f);
    particle.mesh = AEGfxMeshEnd();
    AE_ASSERT_MESG(particle.mesh, "Failed to create particle mesh.");
}

void ParticleSystem::EmitBurst(const AEVec2& position, unsigned int count, float direction, float spread)
{
    for (unsigned int i = 0; i < count && particles.size() < maxParticles; ++i)
    {
        Particle particle;
        InitializeParticle(particle);
        particle.position = position;

        // Randomize the direction within the cone spread
        float angle = direction - spread / 2.0f + (rand() / (float)RAND_MAX) * spread;
        float speedMagnitude = speed * (0.75f + (rand() / (float)RAND_MAX) * 0.5f); // Randomize speed a bit

        // Convert angle and speed into velocity
        particle.velocity.x = static_cast<f32>(cos(angle) * speedMagnitude);
        particle.velocity.y = static_cast<f32>(sin(angle) * speedMagnitude);

        particles.push_back(particle);
    }
}
